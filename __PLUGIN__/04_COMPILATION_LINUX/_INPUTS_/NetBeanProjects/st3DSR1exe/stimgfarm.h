#ifndef STIMGFARM_H
#define STIMGFARM_H

#include <map>
#include <wx/image.h>
#include <wx/wx.h>

/*
	Contient la liste des images

	elle sont indexee par nom de fichier dans data
*/
class stImgFarm {
public:
	static void init();
	static std::map<wxString, wxImage *> data;
};

#endif