/*
Copyright (C) 2009-2026 Erwan Devigon
(formerly SARL Supamonks)

SPDX-License-Identifier: MIT
*/

#ifndef _StereoNode
#define _StereoNode

#include <maya/MPxNode.h>
#include <maya/MFnNumericAttribute.h>
#include <maya/MTypeId.h>

/*Noeud de calcul*/

class Stereo3DSR1 : public MPxNode
{
public:

    Stereo3DSR1();
    virtual				~Stereo3DSR1();

    virtual MStatus		compute( const MPlug& plug, MDataBlock& data );

    static  void*		creator();
    static  MStatus		initialize();

    static void initIDs();

    /*Les inputs et outputs sont sous forme de tableaux*/

    static  MObject		input[];
    static  MObject		output[];

    static MTypeId id;
};

#endif
