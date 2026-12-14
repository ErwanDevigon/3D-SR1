#ifndef ST3DSR1UI_H
#define ST3DSR1UI_H

#include <wx/wx.h>

/*
	Ces fonctions sont destinees a etre appelees par des thread maya
	Elle se chargent de gener des event qui seront traite par stLicense
*/

void initUi(wxString path);
void runUi();
void stopUi();
void cleanupUi();

#endif // ST3DSR1UI_H
