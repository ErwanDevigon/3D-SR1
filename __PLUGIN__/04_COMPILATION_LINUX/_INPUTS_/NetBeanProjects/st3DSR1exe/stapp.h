#ifndef STAPP_H
#define STAPP_H

#include <wx/wx.h>

/*
Cette classe application doit etre cree pour wx
elle contient des pointeurs static vers les fenetres
pour en faciliter l'acces d'un peu partout dans le programme
*/

class stUiFrame;
class stLicense;

void runUi();
void stopUi();
void cleanupUi();

class stApp : public wxApp {
public:
	/*Cette methode cree stLicense*/
	virtual bool OnInit();

	/*Fenetre princpale*/
	static stUiFrame *frame;
	/*Popup de license*/
	static stLicense *licensehandler;
	/*Pointeur vers l'object application*/
	static stApp *appInstance;
	/*Chemin vers le .mll*/
	static wxString appPath;
};

#endif