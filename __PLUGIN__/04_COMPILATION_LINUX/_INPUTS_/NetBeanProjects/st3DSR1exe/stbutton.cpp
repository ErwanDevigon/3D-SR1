#include "stbutton.h"
#include "stuiframe.h"
#include "stimgfarm.h"
#include "stapp.h"

BEGIN_EVENT_TABLE(stButton, wxStaticBitmap)
EVT_LEFT_DOWN(stButton::OnLeftDown)
EVT_LEFT_UP(stButton::OnLeftUp)
EVT_LEAVE_WINDOW(stButton::OnLeave)
END_EVENT_TABLE()

stButton::stButton(wxWindow *parent, wxWindowID id, const wxString &img) :
_image(*stImgFarm::data[img]),
wxStaticBitmap(parent, id, wxBitmap(*stImgFarm::data[img])), _click(false) {
	_downimage = _image.GetSubImage(wxRect(0, 0, _image.GetWidth(), _image.GetHeight()));
	
	/* Draw rect */

	for (int i = 0; i < _downimage.GetWidth(); i++) {
		_downimage.SetRGB(i, 0, 255, 255, 255);
		_downimage.SetRGB(i, _downimage.GetHeight() - 1, 255, 255, 255);
	}

	for (int i = 0; i < _downimage.GetHeight(); i++) {
		_downimage.SetRGB(0, i, 255, 255, 255);
		_downimage.SetRGB(_downimage.GetWidth() - 1, i, 255, 255, 255);
	}
}

void stButton::OnLeftDown(wxMouseEvent& WXUNUSED(event)) {
	_click = true;

	

	SetBitmap(wxBitmap(_downimage));

	Refresh();
}


void stButton::OnLeftUp(wxMouseEvent& WXUNUSED(event)) {
	if (_click) {
		wxCommandEvent evt(wxEVT_COMMAND_BUTTON_CLICKED, GetId());
		stApp::frame->GetEventHandler()->ProcessEvent(evt);
		_click = false;
	}

	SetBitmap(wxBitmap(_image));
	
	Refresh();
}

void stButton::OnLeave(wxMouseEvent& WXUNUSED(event)) {
	_click = false;

	SetBitmap(wxBitmap(_image));
	
	Refresh();
}
