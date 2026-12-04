#ifndef STMAYAEXECUTE_H
#define STMAYAEXECUTE_H

/*
	Ce fichier propose des wrappers autour de maya.utils.executeInMainThreadWithResult
*/

#include <wx/wx.h>
#include <vector>

void maya_execute_nothread(wxString cmd);

/*Execute du code et retourne sans attendre la fin de l'execution*/
void maya_async_execute(wxString cmd);

/*Execute du code en attendant la fin de l'execution*/
void maya_execute(wxString cmd);
void maya_execute(wxString cmd, wxString &result);
void maya_execute(wxString cmd, float &result);
void maya_execute(wxString cmd, int &result);
void maya_execute(wxString cmd, std::vector<wxString> &result);
void maya_execute(wxString cmd, std::vector<int> &result);

#endif
