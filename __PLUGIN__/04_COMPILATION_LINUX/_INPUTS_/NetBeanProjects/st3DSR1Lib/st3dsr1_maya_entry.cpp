/*
Copyright (C) 2009-2026 Erwan Devigon
(formerly SARL Supamonks)

SPDX-License-Identifier: MIT
*/

/*
        Fonction appelees par maya pour inistialiser le plug-in
 */

#include <wx/wx.h>

#include "st3DSR1Node.h"
#include "st3DSR1Cmd.h"

#include <maya/MFnPlugin.h>
#include <maya/MGlobal.h>

#include <wx/filename.h>

/*initialisation du code python*/
void initPythonCode() {
    MGlobal::executePythonCommand("import maya");
    MGlobal::executePythonCommand("import maya.cmds as cmds");
    /*Definit la fonction qui retourne le dossier maya*/

    st3DSR1GetCodeCmd::authorizeDecoding = true;
    MGlobal::executePythonCommand("exec cmds.get3DSR1Code()");
    st3DSR1GetCodeCmd::authorizeDecoding = false;
}

#ifdef _WIN_BUILD
__declspec(dllexport) MStatus initializePlugin(MObject obj)
#else

MStatus initializePlugin(MObject obj)
#endif
{
    MFnPlugin plugin(obj, "SupamonkS", "1.0", "Any");
    
    wxFileName sr1path = wxFileName::DirName(plugin.loadPath(NULL).asWChar());
    sr1path.Normalize(wxPATH_NORM_ABSOLUTE);

    MGlobal::executePythonCommand(wxString::Format(L"def get3DSR1Path(): return '%s'",
            sr1path.GetFullPath().c_str()).c_str());

    Stereo3DSR1::initIDs();

    MStatus status = plugin.registerNode("st3DSR1Node", Stereo3DSR1::id, Stereo3DSR1::creator,
            Stereo3DSR1::initialize);
    if (!status) {
        status.perror("registerNode");
    }

    status = plugin.registerCommand("get3DSR1Code", st3DSR1GetCodeCmd::creator);
    if (!status) {
        status.perror("registerCommand");
    }

    status = plugin.registerCommand("run3DSR1Code", st3DSR1RunCodeCmd::creator);
    if (!status) {
        status.perror("registerCommand");
    }

    initPythonCode();

    int license_result;
    MGlobal::executePythonCommand("st3DSR1Command.waitForLicense()", license_result);

    if (license_result != 1) {
        MGlobal::executePythonCommand("st3DSR1Command.cleanup()");

        MStatus status = plugin.deregisterCommand("run3DSR1Code");
        if (!status) {
            status.perror("deregisterCommand");
        }

        status = plugin.deregisterCommand("get3DSR1Code");
        if (!status) {
            status.perror("deregisterCommand");
        }

        status = plugin.deregisterNode(Stereo3DSR1::id);
        if (!status) {
            status.perror("deregisterNode");
        }
        return MS::kLicenseFailure;
    } else return MS::kSuccess;
}

#ifdef _WIN_BUILD
__declspec(dllexport) MStatus uninitializePlugin(MObject obj)
#else

MStatus uninitializePlugin(MObject obj)
#endif
{
    MFnPlugin plugin(obj);

    MGlobal::executePythonCommand("st3DSR1Command.cleanup()");

    MStatus status = plugin.deregisterCommand("run3DSR1Code");
    if (!status) {
        status.perror("deregisterCommand");
    }

    status = plugin.deregisterCommand("get3DSR1Code");
    if (!status) {
        status.perror("deregisterCommand");
    }

    status = plugin.deregisterNode(Stereo3DSR1::id);
    if (!status) {
        status.perror("deregisterNode");
    }

    return status;
}
