#include "st3dsr1compute.h"

#include "vector3d.h"

#include <math.h>

//#define _MAYA_BUILD

/*Calcul l'angle de champ*/


float calculAngleDeChamp(float CHap, float CFl, float stScaleX, float stScaleZ)
{
	return 2.f * DEGREES(::atanf(25.4f * CHap * stScaleX / (2.f * CFl * stScaleZ)));
}

/*calcul de l'angle alpha en DEGRES en fonction de la distance des lointains (myFp),
du decalage des lointains (myPc),
et du zero parallax (myZpp). Le Zpp doit etre calcul avant l'appel de cette fonction*/
float calculAngleAlpha(float Fp, float Pc, float Zpp, float CHap, float CFl, float stScaleX, float stScaleZ)
{
	if (Fp == 0) Fp = 0.001f;
	if (Fp - Zpp == 0) Fp = Zpp + 0.001f;
	if (Fp - Zpp == 90) Fp = Zpp - 0.001f;

	float stAngleDeChamp = calculAngleDeChamp(CHap, CFl, stScaleX, stScaleZ);
	float stEu = 2.f * Fp * ::tanf(RADIANS(stAngleDeChamp / 2.f));
	float stDl = Pc / 2.f * stEu / 100.f;

	return ::abs(DEGREES(::atanf((Fp - Zpp) / stDl)));
}

/*Calcul la distance entre les cams droite et gauche en mode convergent*/
float calculStDcConverged(float StZpp, float StAngleAlpha)
{
	return ::abs(2.f * StZpp / ::tanf(RADIANS(StAngleAlpha)));
}

/*Calcul la distance entre les cams droite et gauche en mode parallele*/
float calculStDcParallel(float StZpp, float StAngleDeChamp, float in1, float in2)
{
	float stEu = ::abs(2.f * in1 * ::tanf(RADIANS(StAngleDeChamp) / 2.f));
	float stEzpp = ::abs(2.f * StZpp * ::tanf(RADIANS(StAngleDeChamp) / 2.f));
	return ::abs(stEzpp * stEu * in2 / ((stEzpp - stEu) * 100.f));
}

/*calcul de Zpp en fonction du l'utilisation du locator (in11),
de l'orientation de la camera (in16,17,18),
du vecteur entre la camera et le locator (in 13,14,15,19,20,21),
du scale de la camera (in10),
de la distance manuelle du zero parallax(in12),
de la distance et du decalage des lointains (in1 et in2),
de la safezone (in3),
de la distance et du decalage des proches (in22,23),
de l'HorizontalApperture (in8) et de la FocalLength (in9),
du Shift du ZPP (in24)
*/

float calculZpp(float in11, float in16, float in17, float in18, float in19, float in20, float in21,
				float in13, float in14, float in15, float in10, float in12, float in1, float in2,
				float in3, float in22, float in23, float in8, float in9, float in24, float in25)
{

	float tempZpp;

	if (in11 == 1)   //on utilise le locator
	{
		Vector3d stCam2zPaVect(in19 - in13, in20 - in14, in21 - in15), refCamVectX(Vector3d(0, 0, -1).rotateX(in16));
		Vector3d refCamVectY(refCamVectX.rotateY(in17));
		Vector3d refCamVectZ(refCamVectY.rotateZ(in18));

		//produit scalaire
		float projection = stCam2zPaVect * refCamVectZ;

		tempZpp = in24;
		if (projection > 0.) tempZpp += projection;
	}
	else tempZpp = in12;

	float result;

	if (in3 == 1)   // on utilise la safezone
	{
		float stAngleDeChamp = calculAngleDeChamp(in8, in9, in10, in25);
		if (in1 == 0.f) in1 = 0.001f;
		if (in1 - tempZpp == 0.f) in1 = tempZpp + 0.001f;

		float stEu = 2.f * in1 * ::tanf(RADIANS(stAngleDeChamp) / 2.f);
		float stDl = in2 / 2.f * stEu / 100.f;

		float largeur = 2.f * in22 * ::tanf(RADIANS(0.5f * stAngleDeChamp));
		float stDecalageMax = in23 / 2.f * largeur / 100.f;
		float stDecalageUser = stDl * (tempZpp - in22) / (in1 - tempZpp);

		if (stDecalageUser < stDecalageMax) result = tempZpp; //on est dans la safezone
		else result = (in22 * stDl + stDecalageMax * in1) / (stDl + stDecalageMax);
	}
	else result = tempZpp;

	if (result >= in1) result = in1 - 0.01f; //clamp pour que Zpp soit devant Fop
	if (result <= 0.) result = 0.0001f; // clamp pour que Zpp ne passe pas derriere la camera

	return result;
}

/*calcul du Far Objects Plane a partir de FarPlaneUseLocator (in30),
FarPlaneManualValue (in1), stereoCamera.rotate(in16-17-18),
Far_Plane_Locator.translate(in27-28-29), stereoCamera.translate(in13-14-15),
stereoCamera.FarObjectsShift(in31)*/

float calculFOP(float in30, float in1, float in16, float in17,
				float in18, float in27, float in28, float in29,
				float in31, float in13, float in14, float in15)
{

	float result;

	if (in30 == 1)   //on utilise le locator
	{
		Vector3d stCam2FopVect(in27 - in13, in28 - in14, in29 - in15);

		Vector3d refCamVectX(Vector3d(0, 0, -1).rotateX(in16));
		Vector3d refCamVectY(refCamVectX.rotateY(in17));
		Vector3d refCamVectZ(refCamVectY.rotateZ(in18));

		float projection = stCam2FopVect * refCamVectZ;
		result = in31;
		if (projection > 0.) result += projection;
	}
	else result = in1;

	return result;
}

/*calcul du Near Objects Plane a partir de NeaObjectsUseLocator (in35),
FarPlaneManualValue (in36), stereoCamera.rotate(in16-17-18), Near_Plane_Locator.translate(in32-33-34),
stereoCamera.translate(in13-14-15), stereoCamera.FarObjectsShift(in37)*/
float calculNOP(float in35, float in36, float in16,
				float in17, float in18, float in32, float in33,
				float in34, float in37, float in13, float in14,
				float in15)
{

	float result;

	if (in35 == 1)
	{
		Vector3d stCam2NopVect(in32 - in13, in33 - in14, in34 - in15);

		Vector3d refCamVectX(Vector3d(0, 0, -1).rotateX(in16));
		Vector3d refCamVectY(refCamVectX.rotateY(in17));
		Vector3d refCamVectZ(refCamVectY.rotateZ(in18));

		float projection = stCam2NopVect * refCamVectZ;
		result = in37;
		if (projection > 0.) result += projection;
	}
	else result = in36;
	return result;
}

float getOutput_1(std::vector<float>& inputFloat) {
	return 1.f;
}

float getOutput_2(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleAlpha, stAngleDeChamp, stDc;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
			inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);
		if (stAngleAlpha == 90.) stAngleAlpha = 89.99f;

		stDc = calculStDcConverged(stZpp, stAngleAlpha);
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);
			stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
		}
		//else return MS::kUnknownParameter;
	}

	result = stDc;

	return result;
}

float getOutput_3(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleAlpha, stAngleDeChamp, stDc, stLeftCamRelTx;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
		inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		stDc = calculStDcConverged(stZpp, stAngleAlpha);
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);
			stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
		}
		//else return MS::kUnknownParameter;
	}

	if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
	{
		stLeftCamRelTx = -stDc / 2.f;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
		{
			stLeftCamRelTx = 0.f;
		}
		else
		{
			if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
			{
				stLeftCamRelTx = -stDc;
			}
			//else return MS::kUnknownParameter;
		}
	}

	Vector3d LeftCamXvalueVectorX = Vector3d(stLeftCamRelTx, 0, 0).rotateX(inputFloat[CONV_INPUT_ID(16)]);
	Vector3d LeftCamXvalueVectorY = LeftCamXvalueVectorX.rotateY(inputFloat[CONV_INPUT_ID(17)]);
	Vector3d LeftCamXvalueVectorZ = LeftCamXvalueVectorY.rotateZ(inputFloat[CONV_INPUT_ID(18)]);

	result = LeftCamXvalueVectorZ.cx() + inputFloat[CONV_INPUT_ID(13)];

	return result;
}

float getOutput_4(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleAlpha, stAngleDeChamp, stDc, stRightCamRelTx;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
		inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		stDc = calculStDcConverged(stZpp, stAngleAlpha);
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);
			stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
		}
		//else return MS::kUnknownParameter;
	}

	if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
	{
		stRightCamRelTx = stDc / 2.f;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
		{
			stRightCamRelTx = stDc;
		}
		else
		{
			if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
			{
				stRightCamRelTx = 0.;
			}
			//else return MS::kUnknownParameter;
		}
	}

	Vector3d RightCamXvalueVectorX = Vector3d(stRightCamRelTx, 0, 0).rotateX(inputFloat[CONV_INPUT_ID(16)]);
	Vector3d RightCamXvalueVectorY = RightCamXvalueVectorX.rotateY(inputFloat[CONV_INPUT_ID(17)]);
	Vector3d RightCamXvalueVectorZ = RightCamXvalueVectorY.rotateZ(inputFloat[CONV_INPUT_ID(18)]);

	result = RightCamXvalueVectorZ.cx() + inputFloat[CONV_INPUT_ID(13)];

	return result;
}

float getOutput_5(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleDeChamp, stDc;

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		result = 0.;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			if(inputFloat[CONV_INPUT_ID(26)] == 0.)   //mode cameras convergentes
			{
				stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
					inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
					inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
					inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
				stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
					inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
					inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
					inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
				stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
					inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
					inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
					inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
					inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
					inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

				stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

				float stEzpp = 2.f * stZpp * ::tanf(RADIANS(stAngleDeChamp) / 2.f);
				stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
				float stOffset = ::abs(stEzpp / stDc);
				float stOffsetScaled = inputFloat[CONV_INPUT_ID(8)] * inputFloat[CONV_INPUT_ID(10)] / (stOffset * inputFloat[CONV_INPUT_ID(25)]);

				if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
				{
					result = stOffsetScaled / 2.f;
				}
				else
				{
					if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
					{
						result = 0.;
					}
					else
					{
						if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
						{
							result = stOffsetScaled;
						}
						//else return MS::kUnknownParameter;
					}
				}
			}
			else
			{
				if (inputFloat[CONV_INPUT_ID(26)] == 1.)   //mode cameras paralleles
				{
					result = 0.;
				}
				//else return MS::kUnknownParameter;
			}
		}
		//else return MS::kUnknownParameter;
	}

	return result;
}

float getOutput_6(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleDeChamp, stDc;

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		result = 0.;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			if(inputFloat[CONV_INPUT_ID(26)] == 0.)   //mode cameras convergentes
			{
				stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
					inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
					inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
					inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
				stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
					inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
					inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
					inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
				stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
					inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
					inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
					inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
					inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
					inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

				stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

				float stEzpp = 2.f * stZpp * ::tanf(RADIANS(stAngleDeChamp) / 2.f);
				stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
				float stOffset = ::abs(stEzpp / stDc);
				float stOffsetScaled = inputFloat[CONV_INPUT_ID(8)] * inputFloat[CONV_INPUT_ID(10)] / (stOffset * inputFloat[CONV_INPUT_ID(25)]);

				if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
				{
					result = -stOffsetScaled / 2.f;
				}
				else
				{
					if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
					{
						result = -stOffsetScaled;
					}
					else
					{
						if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
						{
							result = 0.;
						}
						//else return MS::kUnknownParameter;
					}
				}
			}
			else
			{
				if (inputFloat[CONV_INPUT_ID(26)] == 1.)   //mode cameras paralleles
				{
					result = 0.;
				}
				//else return MS::kUnknownParameter;
			}
		}
		//else return MS::kUnknownParameter;
	}

	return result;
}

float getOutput_7(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleAlpha;

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		if(inputFloat[CONV_INPUT_ID(6)] == 0.)   //sans contraintes
		{
			stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
				inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
				inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
				inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
			stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
				inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
				inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
				inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
			stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
				inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
				inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
				inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
				inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
				inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

			stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
				inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);



			result = stAngleAlpha;
		}
		else
		{
			if (inputFloat[CONV_INPUT_ID(6)] == 1.)   //contrainte gauche
			{
				result = inputFloat[CONV_INPUT_ID(7)] + 90.f;
			}
			else
			{
				if (inputFloat[CONV_INPUT_ID(6)] == 2.)   //contrainte droite
				{
					stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
						inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
						inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
						inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
					stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
						inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
						inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
						inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
					stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
						inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
						inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
						inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
						inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
						inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

					stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
						inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

					float stRelativeAngle = 180.f -2.f * stAngleAlpha;

					result = inputFloat[CONV_INPUT_ID(7)] + 90.f - stRelativeAngle;
				}
				//else return MS::kUnknownParameter;
			}
		}

		result -= 90.;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			result = 0.;
		}
		//else return MS::kUnknownParameter;
	}

	return result;
}

float getOutput_8(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleAlpha;

	//stereoCameraRight.rotateAxisY
	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		if(inputFloat[CONV_INPUT_ID(6)] == 0.)   //sans contraintes
		{
			stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
				inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
				inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
				inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
			stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
				inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
				inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
				inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
			stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
				inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
				inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
				inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
				inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
				inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

			stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
				inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

			result = 180.f -  stAngleAlpha;
		}
		else
		{
			if (inputFloat[CONV_INPUT_ID(6)] == 1.)   //contrainte gauche
			{
				stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
					inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
					inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
					inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
				stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
					inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
					inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
					inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
				stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
					inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
					inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
					inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
					inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
					inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

				stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
					inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

				float stRelativeAngle = 180.f -2.f * stAngleAlpha;

				result = inputFloat[CONV_INPUT_ID(7)] + 90.f + stRelativeAngle;
			}
			else
			{
				if (inputFloat[CONV_INPUT_ID(6)] == 2.)   //contrainte droite
				{
					result = inputFloat[CONV_INPUT_ID(7)] + 90.f;
				}
				//else return MS::kUnknownParameter;
			}
		}

		result -= 90.;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			result = 0.;
		}
		//else return MS::kUnknownParameter;
	}

	return result;
}

float getOutput_9(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	result = stZpp / inputFloat[CONV_INPUT_ID(25)];

	return result;
}

float getOutput_10(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stLeftCamRelTx, stAngleAlpha, stDc, stAngleDeChamp;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
		inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		stDc = calculStDcConverged(stZpp, stAngleAlpha);
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);
			stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
		}
		//else return MS::kUnknownParameter;
	}

	if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
	{
		stLeftCamRelTx = -stDc / 2.f;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
		{
			stLeftCamRelTx = 0.f;
		}
		else
		{
			if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
			{
				stLeftCamRelTx = -stDc;
			}
			//else return MS::kUnknownParameter;
		}
	}

	Vector3d LeftCamXvalueVectorX = Vector3d(stLeftCamRelTx, 0, 0).rotateX(inputFloat[CONV_INPUT_ID(16)]);
	Vector3d LeftCamXvalueVectorY = LeftCamXvalueVectorX.rotateY(inputFloat[CONV_INPUT_ID(17)]);
	Vector3d LeftCamXvalueVectorZ = LeftCamXvalueVectorY.rotateZ(inputFloat[CONV_INPUT_ID(18)]);

	result = LeftCamXvalueVectorZ.cy() + inputFloat[CONV_INPUT_ID(14)];

	return result;
}

float getOutput_11(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleAlpha, stAngleDeChamp, stDc, stRightCamRelTx;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
		inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		stDc = calculStDcConverged(stZpp, stAngleAlpha);
	}
	else
	{
		if(inputFloat[CONV_INPUT_ID(5)] == 1.)
		{
			stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);
			stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
		}
		//else return MS::kUnknownParameter;
	}

	if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
	{
		stRightCamRelTx = stDc / 2.f;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
		{
			stRightCamRelTx = stDc;
		}
		else
		{
			if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
			{
				stRightCamRelTx = 0.;
			}
			//else return MS::kUnknownParameter;
		}
	}

	Vector3d RightCamXvalueVectorX = Vector3d(stRightCamRelTx, 0, 0).rotateX(inputFloat[CONV_INPUT_ID(16)]);
	Vector3d RightCamXvalueVectorY = RightCamXvalueVectorX.rotateY(inputFloat[CONV_INPUT_ID(17)]);
	Vector3d RightCamXvalueVectorZ = RightCamXvalueVectorY.rotateZ(inputFloat[CONV_INPUT_ID(18)]);

	result = RightCamXvalueVectorZ.cy() + inputFloat[CONV_INPUT_ID(14)];

	return result;
}

float getOutput_12(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleAlpha, stAngleDeChamp, stDc, stLeftCamRelTx;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
		inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		stDc = calculStDcConverged(stZpp, stAngleAlpha);
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);
			stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
		}
		//else return MS::kUnknownParameter;
	}

	if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
	{
		stLeftCamRelTx = -stDc / 2.f;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
		{
			stLeftCamRelTx = 0.f;
		}
		else
		{
			if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
			{
				stLeftCamRelTx = -stDc;
			}
			//else return MS::kUnknownParameter;
		}
	}

	Vector3d LeftCamXvalueVectorX = Vector3d(stLeftCamRelTx, 0, 0).rotateX(inputFloat[CONV_INPUT_ID(16)]);
	Vector3d LeftCamXvalueVectorY = LeftCamXvalueVectorX.rotateY(inputFloat[CONV_INPUT_ID(17)]);
	Vector3d LeftCamXvalueVectorZ = LeftCamXvalueVectorY.rotateZ(inputFloat[CONV_INPUT_ID(18)]);

	result = LeftCamXvalueVectorZ.cz() + inputFloat[CONV_INPUT_ID(15)];

	return result;
}

float getOutput_13(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleAlpha, stAngleDeChamp, stDc, stRightCamRelTx;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	stAngleAlpha = calculAngleAlpha(stFOP, inputFloat[CONV_INPUT_ID(2)], stZpp, inputFloat[CONV_INPUT_ID(8)],
		inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		stDc = calculStDcConverged(stZpp, stAngleAlpha);
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);
			stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
		}
		//else return MS::kUnknownParameter;
	}

	if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
	{
		stRightCamRelTx = stDc / 2.f;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
		{
			stRightCamRelTx = stDc;
		}
		else
		{
			if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
			{
				stRightCamRelTx = 0.;
			}
			//else return MS::kUnknownParameter;
		}
	}

	Vector3d RightCamXvalueVectorX = Vector3d(stRightCamRelTx, 0, 0).rotateX(inputFloat[CONV_INPUT_ID(16)]);
	Vector3d RightCamXvalueVectorY = RightCamXvalueVectorX.rotateY(inputFloat[CONV_INPUT_ID(17)]);
	Vector3d RightCamXvalueVectorZ = RightCamXvalueVectorY.rotateZ(inputFloat[CONV_INPUT_ID(18)]);

	result = RightCamXvalueVectorZ.cz() + inputFloat[CONV_INPUT_ID(15)];

	return result;
}

float getOutput_14(std::vector<float>& inputFloat) {
//#ifdef _MAYA_BUILD
	return inputFloat[CONV_INPUT_ID(16)];
/*#else

	boost::shared_ptr<Referential> ref_base(new Referential(0.f, 0.f, 0.f));

	boost::shared_ptr<Referential> ref_cam_center(new Referential(DEGREES(inputFloat[CONV_INPUT_ID(16)]), DEGREES(inputFloat[CONV_INPUT_ID(17)]), DEGREES(inputFloat[CONV_INPUT_ID(18)])));
	ref_cam_center->setParent(ref_base);

	boost::shared_ptr<Referential> ref_cam_left(new Referential(0.f, 0.f, 0.f));
	ref_cam_left->setParent(ref_cam_center);

	Vector3d dummy(ref_cam_left, 0.f, 0.f, -1.f);
	Vector3d base_dummy(dummy.toRef(ref_base));

	return base_dummy.angleX();
#endif*/

}

float getOutput_15(std::vector<float>& inputFloat) {
//#ifdef _MAYA_BUILD
	return inputFloat[CONV_INPUT_ID(16)];
/*#else
	boost::shared_ptr<Referential> ref_base(new Referential(0.f, 0.f, 0.f));

	boost::shared_ptr<Referential> ref_cam_center(new Referential(DEGREES(inputFloat[CONV_INPUT_ID(16)]), DEGREES(inputFloat[CONV_INPUT_ID(17)]), DEGREES(inputFloat[CONV_INPUT_ID(18)])));
	ref_cam_center->setParent(ref_base);

	boost::shared_ptr<Referential> ref_cam_right(new Referential(0.f, 0.f, 0.f));
	ref_cam_right->setParent(ref_cam_center);

	Vector3d dummy(ref_cam_right, 0.f, 0.f, -1.f);

	Vector3d base_dummy(dummy.toRef(ref_base));

	return base_dummy.angleX();
#endif*/
}

float getOutput_16(std::vector<float>& inputFloat) {
//#ifdef _MAYA_BUILD
	return inputFloat[CONV_INPUT_ID(18)];
/*#else
	boost::shared_ptr<Referential> ref_base(new Referential(0.f, 0.f, 0.f));

	boost::shared_ptr<Referential> ref_cam_center(new Referential(DEGREES(inputFloat[CONV_INPUT_ID(16)]), DEGREES(inputFloat[CONV_INPUT_ID(17)]), DEGREES(inputFloat[CONV_INPUT_ID(18)])));
	ref_cam_center->setParent(ref_base);

	boost::shared_ptr<Referential> ref_cam_left(new Referential(0.f, 0.f, 0.f));
	ref_cam_left->setParent(ref_cam_center);

	Vector3d dummy(ref_cam_left, 0.f, 0.f, -1.f);
	Vector3d base_dummy(dummy.toRef(ref_base));

	return base_dummy.angleZ();
#endif*/
}

float getOutput_17(std::vector<float>& inputFloat) {
//#ifdef _MAYA_BUILD
	return inputFloat[CONV_INPUT_ID(18)];
/*#else
	boost::shared_ptr<Referential> ref_base(new Referential(0.f, 0.f, 0.f));

	boost::shared_ptr<Referential> ref_cam_center(new Referential(DEGREES(inputFloat[CONV_INPUT_ID(16)]), DEGREES(inputFloat[CONV_INPUT_ID(17)]), DEGREES(inputFloat[CONV_INPUT_ID(18)])));
	ref_cam_center->setParent(ref_base);

	boost::shared_ptr<Referential> ref_cam_right(new Referential(0.f, 0.f, 0.f));
	ref_cam_right->setParent(ref_cam_center);

	Vector3d dummy(ref_cam_right, 0.f, 0.f, -1.f);

	Vector3d base_dummy(dummy.toRef(ref_base));

	return base_dummy.angleZ();
#endif*/
}

float getOutput_18(std::vector<float>& inputFloat) {
//#ifdef _MAYA_BUILD
	return inputFloat[CONV_INPUT_ID(17)];
/*#else
	boost::shared_ptr<Referential> ref_base(new Referential(0.f, 0.f, 0.f));

	boost::shared_ptr<Referential> ref_cam_center(new Referential(DEGREES(inputFloat[CONV_INPUT_ID(16)]), DEGREES(inputFloat[CONV_INPUT_ID(17)]), DEGREES(inputFloat[CONV_INPUT_ID(18)])));
	ref_cam_center->setParent(ref_base);

	boost::shared_ptr<Referential> ref_cam_left(new Referential(0.f, getOutput_7(inputFloat), 0.f));
	ref_cam_left->setParent(ref_cam_center);

	Vector3d dummy(ref_cam_left, 0.f, 0.f, -1.f);
	Vector3d base_dummy(dummy.toRef(ref_base));

	return base_dummy.angleY();
#endif*/
}

float getOutput_19(std::vector<float>& inputFloat) {
//#ifdef _MAYA_BUILD
	return inputFloat[CONV_INPUT_ID(17)];
/*#else
	boost::shared_ptr<Referential> ref_base(new Referential(0.f, 0.f, 0.f));

	boost::shared_ptr<Referential> ref_cam_center(new Referential(DEGREES(inputFloat[CONV_INPUT_ID(16)]), DEGREES(inputFloat[CONV_INPUT_ID(17)]), DEGREES(inputFloat[CONV_INPUT_ID(18)])));
	ref_cam_center->setParent(ref_base);

	boost::shared_ptr<Referential> ref_cam_right(new Referential(0.f, getOutput_8(inputFloat), 0.f));
	ref_cam_right->setParent(ref_cam_center);

	Vector3d dummy(ref_cam_right, 0.f, 0.f, -1.f);

	Vector3d base_dummy(dummy.toRef(ref_base));

	return base_dummy.angleY();
#endif*/
}

float getOutput_20(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleDeChamp, stDc;

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		result = 0.;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			if(inputFloat[CONV_INPUT_ID(26)] == 0.)   //mode render Using Film Translate = NO
			{
				result = 0.;

			}
			else
			{
				if (inputFloat[CONV_INPUT_ID(26)] == 1.)   //mode render Using Film Translate = YES
				{
					stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
						inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
						inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
						inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
					stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
						inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
						inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
						inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
					stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
						inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
						inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
						inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
						inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
						inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

					stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

					float stEzpp = 2.f * stZpp * ::tanf(RADIANS(stAngleDeChamp) / 2.f);
					stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
					float stOffset = ::abs(stEzpp / stDc);
					float stOffsetScaled = inputFloat[CONV_INPUT_ID(8)] / stOffset ;

					if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
					{
						result = stOffsetScaled * inputFloat[CONV_INPUT_ID(25)] / (inputFloat[CONV_INPUT_ID(8)] * inputFloat[CONV_INPUT_ID(10)]) ;
						//result = stOffsetScaled * inputFloat[CONV_INPUT_ID(8)] / 2.f ;
					}
					else
					{
						if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
						{
							result = 0.;
						}
						else
						{
							if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
							{
								result = 2.f * stOffsetScaled * inputFloat[CONV_INPUT_ID(25)] / (inputFloat[CONV_INPUT_ID(8)] * inputFloat[CONV_INPUT_ID(10)]) ;

								//result = stOffsetScaled * inputFloat[CONV_INPUT_ID(8)] ;
							}
							//else return MS::kUnknownParameter;
						}
					}
				}
				//else return MS::kUnknownParameter;
			}
		}
		//else return MS::kUnknownParameter;
	}

	return result;
}

float getOutput_21(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp, stAngleDeChamp, stDc;

	if(inputFloat[CONV_INPUT_ID(5)] == 0.)   //mode cameras convergentes
	{
		result = 0.;
	}
	else
	{
		if (inputFloat[CONV_INPUT_ID(5)] == 1.)   //mode cameras paralleles
		{
			if(inputFloat[CONV_INPUT_ID(26)] == 0.)   //mode render Using Film Translate = NO
			{
				result = 0.;
			}
			else
			{
				if (inputFloat[CONV_INPUT_ID(26)] == 1.)   //mode render Using Film Translate = YES
				{
					stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
						inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
						inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
						inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
					stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
						inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
						inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
						inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
					stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
						inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
						inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
						inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
						inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
						inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

					stAngleDeChamp = calculAngleDeChamp(inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(25)]);

					float stEzpp = 2.f * stZpp * ::tanf(RADIANS(stAngleDeChamp) / 2.f);
					stDc = calculStDcParallel(stZpp, stAngleDeChamp, stFOP, inputFloat[CONV_INPUT_ID(2)]);
					float stOffset = ::abs(stEzpp / stDc);
					float stOffsetScaled = inputFloat[CONV_INPUT_ID(8)] / stOffset;

					if(inputFloat[CONV_INPUT_ID(4)] == 0.)   //sans contraintes
					{
						result = -stOffsetScaled * inputFloat[CONV_INPUT_ID(25)] / (inputFloat[CONV_INPUT_ID(8)] * inputFloat[CONV_INPUT_ID(10)]) ;

						//result = -stOffsetScaled * inputFloat[CONV_INPUT_ID(8)] / 2.f;
					}
					else
					{
						if (inputFloat[CONV_INPUT_ID(4)] == 1.)   //contrainte gauche
						{
							result = -2.f * stOffsetScaled * inputFloat[CONV_INPUT_ID(25)] / (inputFloat[CONV_INPUT_ID(8)] * inputFloat[CONV_INPUT_ID(10)]) ;

							//result = -stOffsetScaled * inputFloat[CONV_INPUT_ID(8)];
						}
						else
						{
							if (inputFloat[CONV_INPUT_ID(4)] == 2.)   //contrainte droite
							{
								result = 0.;
							}
							//else return MS::kUnknownParameter;
						}
					}
				}
				//else return MS::kUnknownParameter;
			}
		}
		//else return MS::kUnknownParameter;
	}

	return result;
}

float getOutput_22(std::vector<float>& inputFloat) {
	float result, stFOP, stNOP, stZpp;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);
	stZpp = calculZpp(inputFloat[CONV_INPUT_ID(11)], inputFloat[CONV_INPUT_ID(16)], inputFloat[CONV_INPUT_ID(17)],
		inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(19)], inputFloat[CONV_INPUT_ID(20)],
		inputFloat[CONV_INPUT_ID(21)], inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)],
		inputFloat[CONV_INPUT_ID(15)], inputFloat[CONV_INPUT_ID(10)], inputFloat[CONV_INPUT_ID(12)], stFOP,
		inputFloat[CONV_INPUT_ID(2)], inputFloat[CONV_INPUT_ID(3)], stNOP, inputFloat[CONV_INPUT_ID(23)],
		inputFloat[CONV_INPUT_ID(8)], inputFloat[CONV_INPUT_ID(9)], inputFloat[CONV_INPUT_ID(24)], inputFloat[CONV_INPUT_ID(25)]);

	result = stZpp;

	return result;
}

float getOutput_23(std::vector<float>& inputFloat) {
	float result, stFOP;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);

	result = stFOP;

	return result;
}

float getOutput_24(std::vector<float>& inputFloat) {
	float result, stNOP;

	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);

	result = stNOP;

	return result;
}

float getOutput_25(std::vector<float>& inputFloat) {
	float result, stFOP;

	stFOP = calculFOP(inputFloat[CONV_INPUT_ID(30)], inputFloat[CONV_INPUT_ID(1)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(27)],
		inputFloat[CONV_INPUT_ID(28)], inputFloat[CONV_INPUT_ID(29)], inputFloat[CONV_INPUT_ID(31)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);

	result = stFOP / inputFloat[CONV_INPUT_ID(25)];

	return result;
}

float getOutput_26(std::vector<float>& inputFloat) {
	float result, stNOP;

	stNOP = calculNOP(inputFloat[CONV_INPUT_ID(35)], inputFloat[CONV_INPUT_ID(36)], inputFloat[CONV_INPUT_ID(16)],
		inputFloat[CONV_INPUT_ID(17)], inputFloat[CONV_INPUT_ID(18)], inputFloat[CONV_INPUT_ID(32)],
		inputFloat[CONV_INPUT_ID(33)], inputFloat[CONV_INPUT_ID(34)], inputFloat[CONV_INPUT_ID(37)],
		inputFloat[CONV_INPUT_ID(13)], inputFloat[CONV_INPUT_ID(14)], inputFloat[CONV_INPUT_ID(15)]);

	result = stNOP / inputFloat[CONV_INPUT_ID(25)];

	return result;
}

float getOutput(size_t index, std::vector<float>& inputFloat) {
	switch(index) {
case 1:
	return getOutput_1(inputFloat);
	break;
case 2:
	return getOutput_2(inputFloat);
	break;
case 3:
	return getOutput_3(inputFloat);
	break;
case 4:
	return getOutput_4(inputFloat);
	break;
case 5:
	return getOutput_5(inputFloat);
	break;
case 6:
	return getOutput_6(inputFloat);
	break;
case 7:
#ifdef _MAYA_BUILD
	return getOutput_7(inputFloat);
#else
	return 0.;
#endif
	break;
case 8:
#ifdef _MAYA_BUILD
	return getOutput_8(inputFloat);
#else
	return 0.;
#endif
	break;
case 9:
	return getOutput_9(inputFloat);
	break;
case 10:
	return getOutput_10(inputFloat);
	break;
case 11:
	return getOutput_11(inputFloat);
	break;
case 12:
	return getOutput_12(inputFloat);
	break;
case 13:
	return getOutput_13(inputFloat);
	break;
case 14:
	return getOutput_14(inputFloat);
	break;
case 15:
	return getOutput_15(inputFloat);
	break;
case 16:
	return getOutput_16(inputFloat);
	break;
case 17:
	return getOutput_17(inputFloat);
	break;
case 18:
	return getOutput_18(inputFloat);
	break;
case 19:
	return getOutput_19(inputFloat);
	break;
case 20:
	return getOutput_20(inputFloat);
	break;
case 21:
	return getOutput_21(inputFloat);
	break;
case 22:
	return getOutput_22(inputFloat);
	break;
case 23:
	return getOutput_23(inputFloat);
	break;
case 24:
	return getOutput_24(inputFloat);
	break;
case 25:
	return getOutput_25(inputFloat);
	break;
case 26:
	return getOutput_26(inputFloat);
	break;
default:
	return -31337.f;
	break;
	}
}
