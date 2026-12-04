#include "sttogglebutton.h"
#include "stimgfarm.h"
#include "stuiframe.h"

stToggleButton::stToggleButton(wxWindow *parent, wxWindowID id, std::pair<wxString, wxString> images) : 
stButton(parent, id, images.first),
_images(images)
{
	SetMode(true);
}

bool stToggleButton::GetMode() const {
	return _mode;
}

void stToggleButton::SetMode(bool mode) {

	if (mode) {
		_image = *stImgFarm::data[_images.first];
	} else {
		_image = *stImgFarm::data[_images.second];
	}

	SetBitmap(wxBitmap(_image));

	_mode = mode;
}