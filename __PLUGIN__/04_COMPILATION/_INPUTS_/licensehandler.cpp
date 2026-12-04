#include "licensehandler.h"

#include "stwndid.h"
#include "stapp.h"
#include "stuiframe.h"

#include <wx/textfile.h>

#include "stbase64.h"
#include "streamcipher.h"
#include <wx/datetime.h>

BEGIN_EVENT_TABLE(stLicense, wxFrame)
EVT_CLOSE(stLicense::OnClose)

EVT_BUTTON(ID_LicenseOk,  stLicense::OnOk)
EVT_BUTTON(ID_LicenseCancel,  stLicense::OnCancel)

EVT_BUTTON(ID_RunUi, stLicense::OnRunUi)
EVT_BUTTON(ID_StopUi, stLicense::OnStopUi)
EVT_BUTTON(ID_RequestLicense, stLicense::OnRequestLicense)
EVT_BUTTON(ID_CleanupUi, stLicense::OnCleanup)
EVT_BUTTON(ID_ByteRecv, stLicense::OnByteRecv)
EVT_BUTTON(ID_IntRecv, stLicense::OnIntRecv)
EVT_BUTTON(ID_IdRecv, stLicense::OnIdRecv)

EVT_TIMER(ID_ConnectionTimer, stLicense::OnConnectionTimer)
EVT_TIMER(ID_RunTimer, stLicense::OnRunTimer)

EVT_SOCKET(ID_Socket, stLicense::socketHandler)
END_EVENT_TABLE()

bool stLicense::isLicenseOk = false;
std::vector<std::vector<int> > stLicense::inputIds;
boost::recursive_mutex stLicense::licenseMutex;
boost::condition stLicense::licenseCondition;

void stLicense::OnConnectionTimer(wxTimerEvent& event) {
	/*Verifie connexion*/
	if (!_sock.IsConnected()) {
		if (serverAlreadyLaunched) {
			serverAlreadyLaunched = false;
			handleError(L"Could not launch the license server");
		} else {
			serverAlreadyLaunched = true;
			Show();

			/*Si connexion pas possible on essaye de lancer le serveur si on est en mode bundle*/
			statusMsg->SetLabel(L"Launching server...");

			/*Recupere la commadn de chargement du serveur*/
			wxFileName cmdlinepath(stApp::appPath + wxFileName::GetPathSeparator());
			cmdlinepath.AppendDir(L"3D-SR1");
			cmdlinepath.SetName(L"servercmdline.txt");

			wxTextFile cmdFile(cmdlinepath.GetFullPath());

			if (cmdFile.Open()) {
				wxString command = cmdFile.GetFirstLine();
				/*Si il y a une commande (donc que l'on est en install bundle*/
				if (command != L"") {
					/*On lance le serveur, en attendant la fin de net start*/
					::wxExecute(command, ::wxEXEC_SYNC);
					runTimer.Start(1, true);
				} else {
					handleError(L"Could not connect to nor launch the license server");
				}
			} 
		}
	} else {
		statusMsg->SetLabel(L"");
		serverAlreadyLaunched = false;
		cleanupQueues();
		/*Envoi la cle de chiffrement au serveur*/
		if (!writeSessionKey())
			handleError(L"Could not connect to server, please check hostname and port");
	}
}

void stLicense::OnRunTimer(wxTimerEvent& event) {
	/*Essaye de se connecter une fois que le serveur est lance*/
	wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_RequestLicense);
	GetEventHandler()->AddPendingEvent(evt);
}

/*Methode appelee dans la commande st3DSR1RunUiCmd*/
void stLicense::OnRunUi(wxCommandEvent& event) {
	if (isLicenseOk)
	{
		/*Si pas de fenetre on la clee et on l'affiche*/
		if (stApp::frame == NULL) {
			stApp::frame = new stUiFrame();

			stApp::frame->Show();
		} else {
			/*Sinon la on la restore et on l'expand*/
			stApp::frame->Restore();
			stApp::frame->Show();

			stApp::frame->frameSizer->Show(stApp::frame->notebook);
			stApp::frame->frameSizer->Fit(stApp::frame);
			stApp::frame->Layout();
			stApp::frame->reduce->SetMode(true);
		}
	} else {
		Show();
	}
}

/*event appele lors de la fermeture du plug-in*/
void stLicense::OnStopUi(wxCommandEvent& event) {
	if (stApp::frame != NULL) {
		stApp::frame->Close(true);
	}

	stApp::licensehandler = NULL;

	Destroy();
}

/*Event lorsque l'utilisateur appui sur ok*/
void stLicense::OnOk(wxCommandEvent& event) {
	wxTextFile licenseFile(licensePath.GetFullPath());

	if (licenseFile.Exists()) {
		/*Si le fichier existe on l'ouvre sinon le creer*/
		openFailed = !licenseFile.Open();
	} else {
		openFailed = !licenseFile.Create();
	}

	if (!openFailed) {
		/*Ecriture des infos dans le fichier*/
		licenseFile.Clear();
		licenseFile.AddLine(host->GetValue());
		licenseFile.AddLine(port->GetValue());
		licenseFile.Write();

		/*Genere un event de connexion au serveur*/
		wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_RequestLicense);
		GetEventHandler()->AddPendingEvent(evt);
	} else {
		wxMessageBox(wxString::Format(L"Error : could not create the file %s", licensePath.GetFullPath().c_str()));
	}
}

/*Event du bouton cancel*/
void stLicense::OnCancel(wxCommandEvent& event) {
	/*Signal a isLicenseAcquired() que la methode peut continuer*/
	licenseMutex.unlock();
	licenseCondition.notify_all();
}

/*Event de connexion au serveur*/
void stLicense::OnRequestLicense(wxCommandEvent& event) {
	/*Appel de la methode de connexion au serveur*/
	requestLicense();
}

/*event appele lors de la fermeture du plug-in*/
void stLicense::OnCleanup(wxCommandEvent& event) {
	if (isLicenseOk)
		terminateLicense();

	OnStopUi(event);
}

stLicense::stLicense() :
wxFrame(NULL, wxID_ANY, L"3DSR1 License Manager",
		::wxDefaultPosition, ::wxDefaultSize, wxDEFAULT_DIALOG_STYLE & (~wxCLOSE_BOX)),
		replyCodeReceived(false),
		totalIdLength(-1),
		runTimer(this->GetEventHandler(), ID_RunTimer),
		connectionTimer(this->GetEventHandler(), ID_ConnectionTimer),
		serverAlreadyLaunched(false)
{
        /*Configure le socket pour utiliser des events*/
	_sock.SetEventHandler(*this->GetEventHandler(), ID_Socket);
	_sock.SetNotify(wxSOCKET_INPUT_FLAG | wxSOCKET_LOST_FLAG);
	_sock.Notify(true);

	/*Couleur de la fenetre*/
	SetBackgroundColour(wxColour(L"#444444"));
	SetForegroundColour(wxColour(L"#c7c7c7"));

	/*Interface licence*/
	stLogo *logo = new stLogo(this, wxID_ANY, L"logo.BMP");

	statusMsg = new wxStaticText(this, wxID_ANY, L"");

	wxButton *okButton = new wxButton(this, ID_LicenseOk, L"Ok"); 

	wxButton *cancelButton = new wxButton(this, ID_LicenseCancel, L"Cancel");

	wxStaticText *hostLabel = new wxStaticText(this, wxID_ANY, L"Server host");
	host = new wxTextCtrl(this, wxID_ANY, L"localhost");
	wxStaticText *portLabel = new wxStaticText(this, wxID_ANY, L"Server port");
	port = new wxTextCtrl(this, wxID_ANY, L"8080");

	wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);

	/*Ajoute un espace a gauche*/
	sizer->Add(10, 1, wxGBPosition(0, 0), wxGBSpan(6, 1));
	sizer->Add(logo, wxGBPosition(0, 1), wxGBSpan(1, 2), wxALIGN_LEFT);

	sizer->Add(statusMsg, wxGBPosition(1, 1), wxGBSpan(1, 2), wxEXPAND);

	sizer->Add(hostLabel, wxGBPosition(2, 1), wxGBSpan(1, 1), wxEXPAND);
	sizer->Add(host, wxGBPosition(2, 2), wxGBSpan(1, 1), wxEXPAND);

	sizer->Add(portLabel, wxGBPosition(3, 1), wxGBSpan(1, 1), wxEXPAND);
	sizer->Add(port, wxGBPosition(3, 2), wxGBSpan(1, 1), wxEXPAND);

	wxBoxSizer *buttonsSizer = new wxBoxSizer(::wxHORIZONTAL);
	buttonsSizer->Add(okButton);
	buttonsSizer->AddSpacer(10);
	buttonsSizer->Add(cancelButton);
	sizer->Add(buttonsSizer, wxGBPosition(4, 1), wxGBSpan(1, 2), wxALIGN_CENTER);
	/*Ajoute un espace a droite*/
	sizer->Add(10, 1, wxGBPosition(0, 3), wxGBSpan(6, 1));

	this->SetSizer(sizer);
	sizer->Fit(this);
	Centre(wxBOTH);

	/*Chemin du dossier data*/
	dataPath.Assign(stApp::appPath + wxFileName::GetPathSeparator());
	dataPath.AppendDir(L"3D-SR1");

	dataPath.SetName(L"datapath.txt");

	wxTextFile dataFile(dataPath.GetFullPath());
	if (dataFile.Open()) {

		/*Chemin du fichier des infos serveur*/
		licensePath.Assign(dataFile.GetFirstLine() + wxFileName::GetPathSeparator());

		licensePath.SetName(L"license.txt");

		dataFile.Close();

		/*Lecture des infos serveur*/
		getServerInfo();

		boost::recursive_mutex::scoped_lock lock(stLicense::licenseMutex);

		/*Genere un event de connexion au serveur sur on a pu lire les infos serveur avec succes sinon affiche le popup*/
		if (!openFailed) {
			Hide();
			wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_RequestLicense);
			GetEventHandler()->AddPendingEvent(evt);
		} else {
			handleError(L"Couldn't read the server info file");
		}
	} else {
		handleError(L"Couldn't find datapath.txt");
	}
}

stLicense::~stLicense() {

}

void stLicense::handleError(wxString message) {
	terminateLicense();
	statusMsg->SetLabel(message);
	Show();
}

/*Methode qui est execute dans le thread maya qui attend que l'ont ait une licence ou que l'utilisateur appui sur cancel*/
bool stLicense::isLicenseAcquired(boost::recursive_mutex::scoped_lock &lock) {
	licenseCondition.wait(lock);

	return isLicenseOk;
}

/*lis les infos serveur dans le fichier ou met des valeurs par defaut*/
void stLicense::getServerInfo() {
	wxTextFile licenseFile(licensePath.GetFullPath());

	openFailed = !licenseFile.Open();

	if (!openFailed) {
		host->SetValue(licenseFile.GetFirstLine());
		port->SetValue(licenseFile.GetNextLine());
	} else {
		host->SetValue(L"localhost");
		port->SetValue(L"8563");
	}
}

/*Envoi un int au serveur*/
/*Les donnees envoyes ne sont pas chiffre car o n envoi que la clee*/
bool stLicense::writeInt(int i) {
	_sock.Write(&i, sizeof(int));

	return _sock.LastCount() == sizeof(int);
}

/*Envoi al cle de chiffrement au serveur*/
bool stLicense::writeSessionKey() {
	/*Genere une cle aleatoire*/
	int sessionKey[] = {wxDateTime::UNow().GetMillisecond(), wxDateTime::UNow().GetMillisecond(), wxDateTime::UNow().GetMillisecond(), wxDateTime::UNow().GetMillisecond()};
	cipher.setContext(reinterpret_cast<int *>(sessionKey));

	for (size_t i = 0; i < KEY_SIZE * sizeof(int); i++) {
		reinterpret_cast<char *>(sessionKey)[i] = cipher.encodeByte(reinterpret_cast<char *>(sessionKey)[i]);
	}

	/*Affecte la cle a notre classe de chiffrement*/
	cipher.setContext(reinterpret_cast<int *>(sessionKey));

	/*Envoi al cle au serveur*/
	for (size_t i = 0; i < KEY_SIZE; i++) {
		if (!writeInt(sessionKey[i])) {
			return false;
		}
	}

	return true;
}

/*Methode qui demande la license au serveur*/
void stLicense::requestLicense() {
	wxIPV4address addr;
	addr.Hostname(host->GetValue());
	addr.Service(port->GetValue());

	/*Connexion*/
	_sock.Connect(addr, false);

	connectionTimer.Start(2000, true);
}

/*Pour liberer la license on ferme le socket*/
/*Windows le ferme tout seul si maya est ferme*/
bool stLicense::terminateLicense() {
	/*On process les events restants du socket avant de vider les files d'attente*/
	ProcessPendingEvents();

	cleanupQueues();

	totalIdLength = -1;
	replyCodeReceived = false;
	isLicenseOk = false;

	if (!_sock.IsConnected()) {
		return false;
	}

	_sock.Close();
	return true;
}

void stLicense::socketHandler(wxSocketEvent& event) {
	if (event.GetSocketEvent() == wxSOCKET_INPUT) {
		/*Recoit un octet et envoit un event octet re�u*/
		char buffer;
		event.GetSocket()->Read(&buffer, sizeof(char));
		if (_sock.LastCount() == sizeof(char)) {
			byteQueue.push(buffer);

			wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_ByteRecv);
			GetEventHandler()->AddPendingEvent(evt);
		}
	} else {
		if (event.GetSocketEvent() == wxSOCKET_LOST) {
			/*Ne ferme l'application que si on avait pas de licence*/
			if (!isLicenseOk) {
				/*Si pas d'autre erreure a ete traite*/
				//if (statusMsg->GetLabel() == L"")
				//handleError(L"Connection to the license server was lost");
			}
		}
	}
}

void stLicense::OnByteRecv(wxCommandEvent& event) {
	/*Quand on a un event octet re�u*/
	while (byteQueue.size() >= (sizeof(int) / sizeof(char))) {
		/*On genere des int tant que l'o na assez d'octets en file d'attente*/
		int buffer = 0;

		for (int i = 0; i < sizeof(int) / sizeof(char); i++) {
			/*Decrypte les octets recus*/
			buffer |= static_cast<unsigned int>(cipher.decodeByte(byteQueue.front())) << (i * 8);
			byteQueue.pop();
		}

		intQueue.push(buffer);
		/*Genere un event int recu*/
		wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_IntRecv);
		GetEventHandler()->AddPendingEvent(evt);
	}
}

void stLicense::handleReplyCode() {
	/*Fait les actions appropries pour les differentes valeurs retournees par le serveur*/
	if (intQueue.front() == 1) {
		replyCodeReceived = true;
		intQueue.pop();

		return;
	}

	if (intQueue.front() == 2) {
		handleError(L"Your license is expired");

		return;
	}

	if (intQueue.front() == 3) {
		handleError(L"You don't have more license available");

		return;
	}

	if (intQueue.front() == 4) {
		handleError(L"You didn't activate your license");

		return;
	}

	handleError(L"Unknown error");
}

void stLicense::OnIntRecv(wxCommandEvent& event) {
	while (!intQueue.empty()) {
		/*Si on pas encore recu le code de retour*/
		if (!replyCodeReceived)
		{
			handleReplyCode();
		} else {
			/*Sinon on attend de recevoir la taille totale des id envoye pas le serveur*/
			if (totalIdLength == -1) {
				totalIdLength = intQueue.front();
				intQueue.pop();
			} else {
				/*Touts les autres int sont passe dans id queue*/
				idQueue.push(intQueue.front());
				intQueue.pop();

				/*Genere un event id recu*/
				if (static_cast<int>(idQueue.size()) >= totalIdLength) {
					wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_IdRecv);
					GetEventHandler()->AddPendingEvent(evt);
				}
			}
		}
	}
}

bool stLicense::isIdQueueComplete() {
	/*Fait une copie de la file d'attente*/
	std::queue<int> tmpQueue(idQueue);

	/*On essaye de reconstruire la liste des id en regardant si il y a assez de donnes disponibles*/
	if (tmpQueue.empty())
		return false;

	int numberOfOutputs = tmpQueue.front();
	tmpQueue.pop();

	for (int i = 0; i < numberOfOutputs; i++) {
		if (tmpQueue.empty())
			return false;

		int numberOfInputs = tmpQueue.front();
		tmpQueue.pop();	

		for (int j = 0; j < numberOfInputs; j++) {
			if (tmpQueue.empty())
				return false;

			tmpQueue.pop();
		}
	}

	return true;
}

void stLicense::OnIdRecv(wxCommandEvent& event) {
	/*Si on a recu tous les id alorso nreconstruit la liste*/
	if (isIdQueueComplete()) {
		int numberOfOutputs = idQueue.front();
		idQueue.pop();

		inputIds.resize(numberOfOutputs);

		for (int i = 0; i < numberOfOutputs; i++) {
			int numberOfInputs = idQueue.front();
			idQueue.pop();	

			inputIds[i].resize(numberOfInputs);

			for (int j = 0; j < numberOfInputs; j++) {
				inputIds[i][j] = idQueue.front();
				idQueue.pop();
			}
		}

		/*Une fois tous les ids recus on valide la licence*/
		isLicenseOk = true;
		licenseMutex.unlock();
		licenseCondition.notify_all();
		Hide();
	} else {
		handleError(L"Could not connect to server, please check hostname and port");
	}
}

/*Event appele si on lessaye de fermer la fenetre*/
void stLicense::OnClose(wxCloseEvent& event) {
	/*Empeche la fermeture*/
	if (event.CanVeto())
		event.Veto();
	else {
		if (stApp::frame != NULL) {
			stApp::frame->Close(true);
		}
		stApp::licensehandler = NULL;
		Destroy();
	}
}

void stLicense::cleanupQueues() {
	while (!byteQueue.empty())
		byteQueue.pop();

	while (!intQueue.empty())
		intQueue.pop();

	while (!idQueue.empty())
		idQueue.pop();

	inputIds.clear();
}