#ifndef STLOGO_H
#define STLOGO_H

#include <wx/wx.h>

/*
	Permet d'afficher un logo

	Permet image_name sera recherche dans img farm
*/
class stLogo : public wxStaticBitmap
{
public:
	stLogo(wxWindow *parent, wxWindowID id, const wxString &image_name);
};

#endif