#include "st3DSR1Ui.h"

#include "stapp.h"
#include "licensehandler.h"
#include "stwndid.h"
#include "stmayaexecute.h"

#include <boost/thread/thread.hpp>
#include <boost/shared_ptr.hpp>


boost::thread *thread = NULL;

void threadfunc()
{
	/*Creation de l'application wx dans un thread*/

	/*
	Ce thread contiendra l'event loop de wx

	On doit creer un autre thread sinon maya resterait bloque
	*/

	stApp::appInstance = new stApp();
	stApp::SetInstance(stApp::appInstance);
	int argc = 0;
	wxEntry(argc, static_cast<wxChar**>(NULL));
}

void initUi(wxString path)
{
	/*Sauvegarde du dossier passe par maya*/
	stApp::appPath = wxString(path.c_str());

	/*Lancement du thread qui cree l'application*/
	if (thread == NULL)
		thread = new boost::thread(&threadfunc);
}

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

		thread->join();
		delete thread;
	}
}

void cleanupUi() {
	/*Envoi un message de fin de l'application a stLicense*/
	if (stApp::licensehandler != NULL) {
		wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, ID_CleanupUi);
		stApp::licensehandler->GetEventHandler()->AddPendingEvent(evt);

		thread->join();
		delete thread;
	}
}
