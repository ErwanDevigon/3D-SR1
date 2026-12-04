#include "stmayaexecute.h"

#include <wx/wx.h>
#include <iostream>

void maya_execute(MString cmd) {
	MGlobal::executePythonCommand(wxString::Format(L"maya.utils.executeInMainThreadWithResult(_3dsr1_run, \"\"\"%s\"\"\")", cmd.asWChar()).wc_str());
}

void maya_async_execute(MString cmd) {
	MGlobal::executePythonCommand(wxString::Format(L"maya.utils.executeDeferred(_3dsr1_run, \"\"\"%s\"\"\")", cmd.asWChar()).wc_str());
}

void maya_execute(MString cmd, MString &result) {
	MGlobal::executePythonCommand(wxString::Format(L"maya.utils.executeInMainThreadWithResult(_3dsr1_run, \"\"\"%s\"\"\")", cmd.asWChar()).wc_str(), result);
}

void maya_execute(MString cmd, float &result) {
	double t_result;
	MGlobal::executePythonCommand(wxString::Format(L"maya.utils.executeInMainThreadWithResult(_3dsr1_run, \"\"\"%s\"\"\")", cmd.asWChar()).wc_str(), t_result);
	result = static_cast<float>(t_result);
}

void maya_execute(MString cmd, int &result) {
	MGlobal::executePythonCommand(wxString::Format(L"maya.utils.executeInMainThreadWithResult(_3dsr1_run, \"\"\"%s\"\"\")", cmd.asWChar()).wc_str(), result);
}

void maya_execute(MString cmd, MStringArray &result) {
	MGlobal::executePythonCommand(wxString::Format(L"maya.utils.executeInMainThreadWithResult(_3dsr1_run, \"\"\"%s\"\"\")", cmd.asWChar()).wc_str(), result);
}

void maya_execute(MString cmd, MIntArray &result) {
	MGlobal::executePythonCommand(wxString::Format(L"maya.utils.executeInMainThreadWithResult(_3dsr1_run, \"\"\"%s\"\"\")", cmd.asWChar()).wc_str(), result);
}