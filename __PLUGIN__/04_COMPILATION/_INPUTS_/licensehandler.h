#ifndef STMSGLOOP_H
#define STMSGLOOP_H

#include <wx/wx.h>
#include <wx/filename.h>
#include <wx/socket.h>
#include <vector>
#include <queue>
#include <boost/thread/recursive_mutex.hpp>
#include <boost/thread/condition.hpp>

#include "streamcipher.h"

/*
Cette classe est le popup de license
Elle contient la totalite des fonctions relatives a la gestio nde license

Elle gere aussi les fonction RunUi et StopUi
*/

class stLicense : public wxFrame {
	/*Timer pour attendre le lancement du serveur*/
	wxTimer runTimer;
	/*Time out de la connexion*/
	wxTimer connectionTimer;

	/*Socket pour faire les echanges avec le serveur*/
	wxSocketClient _sock;
	/*Classe pour crypter les ecahnges avec le serveur*/
	StreamCipher cipher;

	/*True si on a une license d'active*/
	static bool isLicenseOk;

	/*Liste d'attente pour les octets qui otn ete recus*/
	std::queue<char> byteQueue;
	/*Liste d'attente pour les octets qui ont ete transformes en int*/
	std::queue<int> intQueue;
	/*Liste d'attente pour les id d'input / output*/
	std::queue<int> idQueue;

	/*True si on a pas reussi a recuperer les infos serveur*/
	bool openFailed;

	/*True si on a recu 1 (license disponible)*/
	bool replyCodeReceived;

	/*True si on a deja essaye de lancer le serveur*/
	bool serverAlreadyLaunched;

	/*Nombre d'id qui seront renvoye par le serveur*/
	int totalIdLength;

	/*Les les infos serveurs*/
	void getServerInfo();
	
	/*Envoi un int via le socket*/
	bool writeInt(int i);
	/*Genere et envoi la cle de cryptage*/
	bool writeSessionKey();

	/*Demande une license*/
	void requestLicense();

	/*Ferme le socket et vide les files d'attente*/
	bool terminateLicense();

	/*Affiche le message d'erreur dans status et interrompt la demande de licence en cours*/
	void handleError(wxString message);

	/*Event appeler par runTimer*/
	void OnRunTimer(wxTimerEvent& event);
	/*Event appele par connectionTimer*/
	void OnConnectionTimer(wxTimerEvent& event);

	/*Event pour creer la fenetre princpale*/
	void OnRunUi(wxCommandEvent& event);
	/*Event pour detruire la fenetre princpale*/
	void OnStopUi(wxCommandEvent& event);

	/*Event bouton ok*/
	void OnOk(wxCommandEvent& event);
	/*Event bouton cancel*/
	void OnCancel(wxCommandEvent& event);
	/*Event de demande de licence*/
	void OnRequestLicense(wxCommandEvent& event);

	/*Event de dechargemetn du plug-in*/
	void OnCleanup(wxCommandEvent& event);

	/*Event octet recu*/
	void OnByteRecv(wxCommandEvent& event);
	/*Event int recu*/
	void OnIntRecv(wxCommandEvent& event);
	/*Event id recu*/
	void OnIdRecv(wxCommandEvent& event);

	/*Methode qui gere les different code de retour*/
	void handleReplyCode();

	/*Methode pour verifier que l'on reçu tous les ids du serveur*/
	bool isIdQueueComplete();

	/*Vide les files d'attente*/
	void cleanupQueues();

	/*Chemin vers le fichier datapath.txt*/
	wxFileName dataPath;
	/*Chemin vers le fichier license.txt*/
	wxFileName licensePath;

	/*Label du message d'eereur*/
	wxStaticText *statusMsg;
	wxTextCtrl *host;
	wxTextCtrl *port;

	/*Event appeler par le socket*/
	void socketHandler(wxSocketEvent& event);
	
	/*Event appeler lors de la fermeture de la fenetre*/
	void OnClose(wxCloseEvent& event);
public:
	/*Methode appelee par le thread maya depuis initializePlugin pour attendre l'obtention de la licence*/
	static bool isLicenseAcquired(boost::recursive_mutex::scoped_lock &lock);

	/*
	Tableau du correpondance Entree / Sorties
	Le premier tableau est par sortie, et ensuite on a une tableau des entrees associees a cette sortie
	*/
	static std::vector<std::vector<int> > inputIds;

	/*Objects de synchronization pour attendre l'obtentio nde la licence*/
	/*Sont static pour etre instancie automatiquement*/
	static boost::recursive_mutex licenseMutex;
	static boost::condition licenseCondition;

	/*Les initialisations sont fites dans le contructeur*/
	stLicense();
	~stLicense();

	DECLARE_EVENT_TABLE()
};

#endif