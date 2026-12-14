/*
Copyright (C) 2009-2026 Erwan Devigon
(formerly SARL Supamonks)

SPDX-License-Identifier: MIT
*/

#include "st3DSR1Cmd.h"

#include <maya/MGlobal.h>
#include <maya/MArgList.h>
#include "streamcipher.h"
#include "stpythoncode.h"

/*Ces fonctions permettent d'acceder facilement au diferentres parties du registre d'etat*/

/*Dechiffre le code python*/
void decodePythonData()
{
	StreamCipher cipher(stPythonCode::cipherState);
	unsigned int i;
	for (i = 0; i < stPythonCode::getPythonSize() - 1; i++)
    {
		stPythonCode::getPythonData()[i] = cipher.decodeByte(stPythonCode::getPythonData()[i]);
    }

	stPythonCode::getPythonData()[i] = '\0';
}

bool st3DSR1GetCodeCmd::alreadyLoaded(false);
bool st3DSR1GetCodeCmd::authorizeDecoding(false);

void *st3DSR1GetCodeCmd::creator()
{
    return new st3DSR1GetCodeCmd();
}

/*Retourne le code python a executer si il n'est pas deja charge*/
MStatus st3DSR1GetCodeCmd::doIt(const MArgList& args)
{
    if (authorizeDecoding) {
        clearResult();

        /*Dechiffrage du code python*/
        decodePythonData();

        /*On le convertit en string Maya*/
        MString result;
		result.setUTF8(reinterpret_cast<char *>(stPythonCode::getPythonData()));

		/*Suppression du code python*/
		for (size_t i = 0; i < stPythonCode::getPythonSize(); i++) {
			stPythonCode::getPythonData()[i] = '\0';
		}

        setResult(result);
    }

    return MS::kSuccess;
}

st3DSR1GetCodeCmd::~st3DSR1GetCodeCmd() {

}

void *st3DSR1RunCodeCmd::creator()
{
    return new st3DSR1RunCodeCmd();
}

/*Retourne le code python a executer si il n'est pas deja charge*/
MStatus st3DSR1RunCodeCmd::doIt(const MArgList& args)
{
    if (args.length() == 1) {
		MString command;
		args.get(0, command);

                MGlobal::executePythonCommand(command, false, false);
    }

    return MS::kSuccess;
}

st3DSR1RunCodeCmd::~st3DSR1RunCodeCmd() {

}
