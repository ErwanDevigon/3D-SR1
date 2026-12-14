#include "stapp.h"

#include "stimgfarm.h"
#include "licensehandler.h"

IMPLEMENT_APP_NO_MAIN(stApp)

stApp *stApp::appInstance = NULL;
stUiFrame *stApp::frame = NULL;
stLicense *stApp::licensehandler = NULL;
wxString stApp::appPath = L"";

bool stApp::OnInit()
{
	/*Initialisation de la liste des images*/
	stImgFarm::init();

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