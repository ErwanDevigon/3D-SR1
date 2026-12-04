#include "stapp.h"

#include "stimgfarm.h"
#include "licensehandler.h"
#include "stMayaCom.h"
#include "stwndid.h"
#include <wx/stdpaths.h>
#include <wx/filename.h>

stApp *stApp::appInstance = NULL;
stUiFrame *stApp::frame = NULL;
stLicense *stApp::licensehandler = NULL;
wxString stApp::appPath;

void runUi()
{
	/*Envoi un message d'affichage de la fenetre 3DSR1 a stLicense*/
	if (stApp::licensehandler != NULL) {
		wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_RunUi);
		stApp::licensehandler->GetEventHandler()->AddPendingEvent(evt);
	}
}

void stopUi() {
	/*Envoi un message de destruction de la fenetre 3DSR1 a stLicense*/
	if (stApp::licensehandler != NULL) {
		wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_StopUi);
		stApp::licensehandler->GetEventHandler()->AddPendingEvent(evt);
	}
}

void cleanupUi() {
	/*Envoi un message de fin de l'application a stLicense*/
	if (stApp::licensehandler != NULL) {
		wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_CleanupUi);
		stApp::licensehandler->GetEventHandler()->AddPendingEvent(evt);
	}
}

bool stApp::OnInit()
{
	/*Initialisation de la liste des images*/
	stImgFarm::init();

        wxSocketBase::Initialize();

        if (argc == 2) {
            stMayaCom::setPort(argv[1]);
        } else {
            wxMessageBox(L"The plug-in port wasn't specified", L"3D-SR1");
            return false;
        }

        if (!stMayaCom::getInstance()->isConnected()) {
            wxMessageBox(L"Could not connect to the plug-in", L"3D-SR1");
            return false;
        }

        wxFileName filename(wxStandardPaths().GetExecutablePath());
        filename.SetFullName(L"");
        appPath = filename.GetFullPath();
        
	/*
	Creation de stLicense
	*/
	licensehandler = new stLicense();	

	/*
	L'event loop de wx ne se finira pas tant que stLicense n'est pas detruite
	*/
	SetTopWindow(licensehandler);

	return true;
}

IMPLEMENT_APP(stApp)