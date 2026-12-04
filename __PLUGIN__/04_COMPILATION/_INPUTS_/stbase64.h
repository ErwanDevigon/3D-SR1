#ifndef STBASE64_H
#define STBASE64_H

#include <wx/wx.h>

/*Bibliotheque d'encodage en base64, n'est plus utilise*/

wxString base64_encode(const unsigned char* , size_t len);
wxString base64_decode(const wxString &s);

#endif