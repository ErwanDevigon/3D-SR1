/*
Copyright (C) 2009-2026 Erwan Devigon
(formerly SARL Supamonks)

SPDX-License-Identifier: MIT
*/

#ifndef _StereoCmd
#define _StereoCmd

#include <maya/MPxCommand.h>

/*Commande maya qui lance l'interface */

class st3DSR1RunUiCmd : public MPxCommand
{
public:
    static void *creator();

    MStatus doIt(const MArgList& args);

	virtual ~st3DSR1RunUiCmd();
};

/*
Retourne le code python a executer
Utiliser une commande permet qui ne soit pas affiche dans command list
*/
class st3DSR1GetCodeCmd : public MPxCommand
{
public:
	/*Permet de savoir si les fonctions python on deja ete chargees*/
    static bool alreadyLoaded;
    /*Permet de decoder le code python que quand l'on a besoin de le charger*/
    static bool authorizeDecoding;

    static void *creator();

    MStatus doIt(const MArgList& args);

	virtual ~st3DSR1GetCodeCmd();
};

#endif

