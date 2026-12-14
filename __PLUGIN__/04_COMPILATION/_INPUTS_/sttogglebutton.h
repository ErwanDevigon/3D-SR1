#ifndef STANIMBUTTON_H
#define STANIMBUTTON_H

#include <wx/wx.h>
#include "stbutton.h"

/*
Classe qui cree des boutons a deux etats
*/
class stToggleButton : public stButton
{
	/*true = anim, false = render*/
	bool _mode;
	std::pair<wxString, wxString> _images;
public:
	stToggleButton(wxWindow *parent, wxWindowID id, std::pair<wxString, wxString> images);

	bool GetMode() const;
	void SetMode(bool mode);
};

#endif