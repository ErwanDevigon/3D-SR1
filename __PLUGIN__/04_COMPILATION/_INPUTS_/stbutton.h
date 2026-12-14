#ifndef STBUTTON_H
#define STBUTTON_H

#include <wx/wx.h>

/*
Classe qui simule un bouton a partir d'une image static
*/

class stButton: public wxStaticBitmap
{
	/*Permet de savoir si on a reçu un event LEFT_DOWN*/
	bool _click;
protected:
	wxImage _image;
	wxImage _downimage;
public:
	stButton(wxWindow *parent, wxWindowID id, const wxString &img);

	/*Divers event pour simuler un bouton*/
	void OnLeftDown(wxMouseEvent& event);
	void OnLeftUp(wxMouseEvent& event);
	void OnLeave(wxMouseEvent& event);

	DECLARE_EVENT_TABLE()
};

#endif