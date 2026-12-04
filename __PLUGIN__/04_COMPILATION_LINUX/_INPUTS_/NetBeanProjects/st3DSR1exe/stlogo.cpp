#include "stlogo.h"

#include <wx/image.h>
#include "stimgfarm.h"

stLogo::stLogo(wxWindow *parent, wxWindowID id, const wxString &image_name) :
wxStaticBitmap(parent, id, wxBitmap(*stImgFarm::data[image_name]))
{
	SetBackgroundColour(wxColour(L"#444444"));
}