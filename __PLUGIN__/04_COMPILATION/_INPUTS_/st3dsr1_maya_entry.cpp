/*
Copyright (C) 2009-2026 Erwan Devigon
(formerly SARL Supamonks)

SPDX-License-Identifier: MIT
*/

/*
	Fonction appelees par maya pour inistialiser le plug-in
*/

#include "st3DSR1Node.h"
#include "st3DSR1Cmd.h"
#include "st3DSR1Ui.h"
#include "stjobdispatchercmd.h"
#include "licensehandler.h"
#include "stapp.h"

#include <maya/MFnPlugin.h>
#include <maya/MGlobal.h>

/*initialisation du code python*/
void initPythonCode() {
	MGlobal::executePythonCommand("import maya.cmds as cmds");
	/*Definit la fonction qui retourne le dossier maya*/
	MGlobal::executePythonCommand(wxString::Format(L"def get3DSR1Path(): return '%s'", stApp::appPath.c_str()).c_str());

	st3DSR1GetCodeCmd::authorizeDecoding = true;
	MGlobal::executePythonCommand("exec cmds.get3DSR1Code()");
	st3DSR1GetCodeCmd::authorizeDecoding = false;

	/*
	Fonction utilisee pour contourner des bugs de maya.utils.executeInMainThreadWithResult
	*/
	MGlobal::executePythonCommand("def _3dsr1_run(code): return eval(code)");
}

#ifdef _WIN_BUILD
__declspec(dllexport) MStatus initializePlugin(MObject obj)
#else
MStatus initializePlugin(MObject obj)
#endif
{
	MFnPlugin plugin(obj, "SupamonkS", "1.0", "Any");

	/*
	Permet que la fenetre de license d'envoi de signal de de reception de licence avant que l'on soit en wait
	*/

	boost::recursive_mutex::scoped_lock lock(stLicense::licenseMutex);

	/*Initialisation de l'interface*/
	initUi(plugin.loadPath().asWChar());

	if (stLicense::isLicenseAcquired(lock)) {
		MStatus status = plugin.registerNode("st3DSR1Node", Stereo3DSR1::id, Stereo3DSR1::creator,
			Stereo3DSR1::initialize);
		if (!status)
		{
			status.perror("registerNode");
		}

		status = plugin.registerCommand("st3DSR1RunUi", st3DSR1RunUiCmd::creator);
		if (!status)
		{
			status.perror("registerCommand");
		}

		status = plugin.registerCommand("get3DSR1Code", st3DSR1GetCodeCmd::creator);
		if (!status)
		{
			status.perror("registerCommand");
		}

		status = plugin.registerCommand("stJobDispatcher", stJobDispatcherCmd::creator);
		if (!status)
		{
			status.perror("registerCommand");
		}

		initPythonCode();

		return MS::kSuccess;
	} else {
		cleanupUi();
		return MS::kLicenseFailure;
	}
}

#ifdef _WIN_BUILD
__declspec(dllexport) MStatus uninitializePlugin(MObject obj)
#else
MStatus uninitializePlugin(MObject obj)
#endif
{
	MFnPlugin plugin(obj);

	/*Destruction de l'interface*/
	cleanupUi();

	MStatus status = plugin.deregisterCommand("stJobDispatcher");
	if (!status)
	{
		status.perror("deregisterCommand");
	}

	status = plugin.deregisterCommand("get3DSR1Code");
	if (!status)
	{
		status.perror("deregisterCommand");
	}

	status = plugin.deregisterCommand("st3DSR1RunUi");
	if (!status)
	{
		status.perror("deregisterCommand");
	}

	status = plugin.deregisterNode(Stereo3DSR1::id);
	if (!status)
	{
		status.perror("deregisterNode");
	}

	return status;
}
