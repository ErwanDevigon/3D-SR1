/*
Copyright (C) 2009-2026 Erwan Devigon
(formerly SARL Supamonks)

SPDX-License-Identifier: MIT
*/


#include "st3DSR1Node.h"
#include "Vector3d.h"
#include "st3dsr1compute.h"
#include "licensehandler.h"

#include <maya/MPlug.h>
#include <maya/MDataBlock.h>
#include <maya/MDataHandle.h>
#include <maya/MGlobal.h>
#include <math.h>
#include <vector>
#include <wx/string.h>

/*Les numeros des ids connectes entre eux sont maintenant envoyes par le serveur de licence*/

/*Id du plug-in*/
MTypeId Stereo3DSR1::id(0x45454);

/*Allocation statique des objets d'input*/
MObject Stereo3DSR1::input[] = {MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
                                MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
                                MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
                                MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
                                MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
                                MObject(), MObject()
                               };

/*Allocation statique des objets d'output*/
MObject Stereo3DSR1::output[] = {MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
                                 MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
                                 MObject(), MObject(), MObject(), MObject(), MObject(), MObject(), MObject(),
                                 MObject(), MObject(), MObject(), MObject(), MObject()
                                };


/*Constructeur*/
Stereo3DSR1::Stereo3DSR1()
{

}

/*Destructeur*/
Stereo3DSR1::~Stereo3DSR1()
{

}

MStatus Stereo3DSR1::compute( const MPlug& plug, MDataBlock& data )
{
    unsigned int i_output;

    /*Retrouve l'id de l'output*/
	for (i_output = 0; i_output < stLicense::inputIds.size(); i_output++)
    {
        if (output[i_output] == plug)
            break;
    }

    //Si output pas trouve
    if (i_output == stLicense::inputIds.size()) return MS::kUnknownParameter;

    /*Contiendra les inFloat*/
    std::vector<float> inputFloat;
    inputFloat.resize(NUMBER_OF_INPUT);

    //recupere les float des entrees
    for (unsigned int i_input = 0; i_input < stLicense::inputIds[i_output].size(); i_input++)
    {
        unsigned int input_id = stLicense::inputIds[i_output][i_input] - 1;
        inputFloat[input_id] = data.inputValue(input[input_id]).asFloat();
    }

    i_output++;

    data.outputValue(plug).setFloat(getOutput(i_output, inputFloat));
    data.setClean(plug);

    return MS::kSuccess;
}

void* Stereo3DSR1::creator()
{
    return new Stereo3DSR1();
}

MStatus Stereo3DSR1::initialize()
{
    MStatus	stat;

    /*Create the inputs*/
    MFnNumericAttribute *nAttr;
    for (unsigned int i = 0; i < NUMBER_OF_INPUT; i++)
    {
        nAttr = new MFnNumericAttribute();

		input[i] = nAttr->create(wxString::Format(L"input%d", i + 1).wc_str(), wxString::Format(L"in%d", i + 1).wc_str(), MFnNumericData::kFloat, 0.0 );

        nAttr->setStorable(true);
		nAttr->setHidden(true);
        nAttr->setKeyable(false);

        stat = addAttribute(input[i]);
        if (!stat)
        {
            stat.perror("addAttribute");
            return stat;
        }
    }

    /*Browse output list*/
    for (unsigned int i = 0; i < stLicense::inputIds.size(); i++)
    {
        nAttr = new MFnNumericAttribute();

        output[i] = nAttr->create(wxString::Format(L"output%d", i + 1).wc_str(), wxString::Format(L"out%d", i + 1).wc_str(), MFnNumericData::kFloat, 0.0 );

        // Attribute is read-only because it is an output attribute
        nAttr->setWritable(false);
        // Attribute will not be written to files when this type of node is stored
        nAttr->setStorable(false);

        stat = addAttribute(output[i]);
        if (!stat)
        {
            stat.perror("addAttribute");
            return stat;
        }

        /*Browse input list connected to this output*/
        for (unsigned int j = 0; j < stLicense::inputIds[i].size(); j++)
        {
            /*Connects the input and the output*/
            stat = attributeAffects(input[CONV_INPUT_ID(stLicense::inputIds[i][j])], output[i]);
            if (!stat)
            {
                stat.perror("attributeAffects");
                return stat;
            }
        }
    }

    return MS::kSuccess;

}

