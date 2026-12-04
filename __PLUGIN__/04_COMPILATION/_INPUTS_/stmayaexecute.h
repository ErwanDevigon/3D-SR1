#ifndef STMAYAEXECUTE_H
#define STMAYAEXECUTE_H

/*
	Ce fichier propose des wrappers autour de maya.utils.executeInMainThreadWithResult
*/

#include <maya/MGlobal.h>
#include "vector3d.h"

/*Execute du code et retourne sans attendre la fin de l'execution*/
void maya_async_execute(MString cmd);

/*Execute du code en attendant la fin de l'execution*/
void maya_execute(MString cmd);
void maya_execute(MString cmd, MString &result);
void maya_execute(MString cmd, float &result);
void maya_execute(MString cmd, int &result);
void maya_execute(MString cmd, MStringArray &result);
void maya_execute(MString cmd, MIntArray &result);

#endif
