# Copyright (C) 2009-2026 Erwan Devigon
# (formerly SARL Supamonks)
#
# SPDX-License-Identifier: MIT

#Create_Delete_3DSR1rig - v5j.py
#print "_______version du script : Create_Delete_3DSR1rig_v5j.py _______ "

# HISTORY
# Ajout des atributs DistanceDesProches et DecalageDesProches
# On casse le lien Stereo.filmBackOutPutLeft --> stereoCameraLeftShape.horizontalFilmOffset que l'on remplace par le lien stereo.filmOffsetLeftCam --> stereoCameraLeftShape.horizontalFilmOffset
# On lie le scale de la camCenter au scale de camRight et camLeft
# On lie l'orientation du locator a celle de camCenter
# Plug des "display options" de la cam ref vers cam centrale, puis de la cam centrale vers les cams left & right.
# 4c: ajout du switch renderUsingFilmTranslate
# 4d: pas de changement
# 4d: ajout de l'attribut cache "ZPPDistance" servant pour le monitoring
# 4d: gestion des noms absolus pour pouvoir creer plusieurs rigs a la suite
# 5a: ajout des attributs relatifs aux NearObjectsPlane et FarObjectsPlane
# 5b: ajout de deux frustum nodes pour les Far et Near Objects
# 5b: ajout de deux attributs Far et Near Objects Plane sur le noeud de Shape
# 5c: changement de la nature des attributs de Float a Enum
# 5c: maj des nicename des attributs
# 5c: defaut value de AngledeContrainte mis a 0 au lieu de 90
# 5c: on retire l'attribut ModeAngleContraint et on renomme le nicename ModePositionCamerasContrainte
# 5c: ajout du caractere "|" au nom absolu de la camera
# 5d: utilise la version 1a du plugin
# 5e: utilise le plugin compile en C++
# 5f: utilise le creator compile avec le plugin
# 5i: corrige le bug constate lorsqu'on cree un rig 3DSR1 apres avoir cree un rig stereo maya
# 5j: nouveau nom des attributs


# script qui cree un rig 3DSR1
# Cameras Left et Right en coordonnees absolues
# fait pour la version Plugin3DSR1_I_100526_v1a du plugin 

from maya.app.stereo import stereoCameraRig
#import stereo_rig_GUY_100616_v5e as stereo
import maya.cmds as cmds
import os

#---------------------------------------------------------------------------------------------
def getReal3DSR1Path():
	return os.path.join(get3DSR1Path(), "3D-SR1").replace("\\", "/")



#---------------------------------------------------------------------------------------------
def create_3DSR1rig():
	default_value_loaded = False
	creation_script_loaded = False
	nomRig = ""

	#----------- Definition des valeurs par defaut pour la creation de rig 3DSR1
	import maya,os
	path = getReal3DSR1Path()
		# load de Default_Values_UserScript_3DSR1
	try:
		code_file = open(os.path.join(path, "Default_Values_UserScript_3DSR1.py").replace("\\", "/"))
		exec(code_file)
		code_file.close()				
		default_value_loaded = True
	except IOError:
		pass
		
	if not default_value_loaded:
		maya.mel.eval('warning "The file Default_Values_UserScript_3DSR1.py was not found in any directory referenced by the PYTHONPATH environment variable. Factory settings have been applied to the 3DSR1 rig";')
		exec("""
def default_RigName():
	return "rig3DSR1_1"
	
def default_Shelf():
	return "_3DSR1"

def default_ConvergencePlaneManualValue():
	return 1

# FAR PLANE DISTANCE
def default_FarPlaneManualValue():
	return 800

# FAR OBJECTS OFFSET
def default_StereoManagementOffset():
	return 1

# NEAR PLANE DISTANCE
def default_NearPlaneManualValue():
	return 0.5

# NEAR OBJECTS OFFSET
def default_NearObjectsMaxOffset():
	return 2

# CAMERAS MODE (Converged or Parallel)
def default_StereoMode():
	return 1

# CAMERAS CONSTRAINTS (Free, Left constraint, Right constraint)
def default_CameraMode():
	return 1

# CONSTRAINT ANGLE (for Left/Right constraint modes)
def default_ConstrainedCameraAngleValue():
	return 0

""")


	#----------- Load du script Camera_Creation_UserScript_3DSR1.py
	try:
		code_file = open(os.path.join(path, "Camera_Creation_UserScript_3DSR1.py").replace("\\", "/"))
		exec(code_file)
		code_file.close()
		creation_script_loaded = True
	except IOError:
		pass
		
	if not creation_script_loaded:
		try:
			maya.mel.eval('warning "The file Camera_Creation_UserScript_3DSR1.py was not found in any directory referenced by the PYTHONPATH environment variable.";')
		finally:
			pass
	else :
		# execution du script utilisateur
		nomRig = rig_3dsr1_creation_UserFn()
		
	#----------- Loader le plugin stereo inclu dans Maya
	cmds.loadPlugin( 'stereoCamera' , quiet=True)

	#----------- Creation du groupe
	# si rig_3dsr1_creation_UserFn ne renvoit aucun nom, on met le nom par defaut
	if nomRig == "":
		nomRig=default_RigName()


	myGroup=cmds.group(name= nomRig, empty=True)
	cmds.setAttr(myGroup+".translate",lock=True)
	cmds.setAttr(myGroup+".rotate",lock=True)
	cmds.setAttr(myGroup+".scale",lock=True)

	#----------- Creation de la camera stereo
	
	myStereoCameraRig = stereoCameraRig.createStereoCameraRig(rigName='StereoCamera')  # Result: [u'stereoCamera', u'stereoCameraLeft', u'stereoCameraRight'] #
	cmds.select(myStereoCameraRig)
	myStereoCameraRig = cmds.ls(sl=1,l=1)
	
	#----------- Ajout des attributs
	#+++++++Convergence Plane
	
	cmds.addAttr(myStereoCameraRig[0], ln="ConvergencePlaneUseLocator", nn="Convergence Plane Use Locator", at="bool", dv=0)
	cmds.setAttr(myStereoCameraRig[0]+".ConvergencePlaneUseLocator", e=True, keyable=True)
	
	cmds.addAttr(myStereoCameraRig[0], ln="ConvergencePlaneShift", nn="Convergence Plane Shift", at="double", dv=0)
	cmds.setAttr(myStereoCameraRig[0]+".ConvergencePlaneShift", e=True, keyable=True)
	
	val = default_ConvergencePlaneManualValue()
	cmds.addAttr(myStereoCameraRig[0], ln="ConvergencePlaneManualValue", nn="Convergence Plane Manual Value", at="double", min=0, dv=val)
	cmds.setAttr(myStereoCameraRig[0]+".ConvergencePlaneManualValue", e=True, keyable=True)

	#+++++++Far Objects
	cmds.addAttr(myStereoCameraRig[0], ln="FarPlaneUseLocator", nn="Far Plane Use Locator", at="bool", dv=0)
	cmds.setAttr(myStereoCameraRig[0]+".FarPlaneUseLocator", e=True, keyable=True)
	
	cmds.addAttr(myStereoCameraRig[0], ln="FarPlaneShift", nn="Far Plane Shift from Locator", at="double", dv=0)
	cmds.setAttr(myStereoCameraRig[0]+".FarPlaneShift", e=True, keyable=True)
	
	val = default_FarPlaneManualValue()
	cmds.addAttr(myStereoCameraRig[0], ln="FarPlaneManualValue", nn="Far Plane Manual Value", at="double",min=0, dv=val)
	cmds.setAttr(myStereoCameraRig[0]+".FarPlaneManualValue", e=True, keyable=True)
	
	val = default_StereoManagementOffset()
	cmds.addAttr(myStereoCameraRig[0], ln="StereoManagementOffset", nn="Stereo Management Offset (%)", at="double", min=0, max=10, dv=val)
	cmds.setAttr(myStereoCameraRig[0]+".StereoManagementOffset", e=True, keyable=True)

	#+++++++Near Objects
	cmds.addAttr(myStereoCameraRig[0], ln="NearPlaneUseLocator", nn="Near Plane Use Locator", at="bool", dv=0)
	cmds.setAttr(myStereoCameraRig[0]+".NearPlaneUseLocator", e=True, keyable=True)

	cmds.addAttr(myStereoCameraRig[0], ln="NearPlaneShift", nn="Near Plane Shift from Locator", at="double", dv=0)
	cmds.setAttr(myStereoCameraRig[0]+".NearPlaneShift", e=True, keyable=True)
	
	val = default_NearPlaneManualValue()
	cmds.addAttr(myStereoCameraRig[0], ln="NearPlaneManualValue", nn="Near Plane Manual Value", at="double", min=0, dv=val)
	cmds.setAttr(myStereoCameraRig[0]+".NearPlaneManualValue", e=True, keyable=True)

	val = default_NearObjectsMaxOffset()
	cmds.addAttr(myStereoCameraRig[0], ln="NearObjectsMaxOffset", nn="Near Objects Max Offset (%)", at="double", min=0, max=10, dv=val)
	cmds.setAttr(myStereoCameraRig[0]+".NearObjectsMaxOffset", e=True, keyable=True)

	#+++++++Camera Modes
	cmds.addAttr(myStereoCameraRig[0], ln="NearPlaneUseSafeZone", nn="Near Plane Use Safe Zone", at="bool")
	cmds.setAttr(myStereoCameraRig[0]+".NearPlaneUseSafeZone", e=True, keyable=True)

	val = default_StereoMode()
	cmds.addAttr(myStereoCameraRig[0], ln="StereoMode", nn="Stereo Mode", at="enum",  enumName="Converged:Parallel", dv=val)
	cmds.setAttr(myStereoCameraRig[0]+".StereoMode", e=True, keyable=True)

	val = default_CameraMode()
	cmds.addAttr(myStereoCameraRig[0], ln="CameraMode", nn="Camera Mode", at="enum", enumName="Free:Left Constraint:Right Constraint" , dv=val)
	cmds.setAttr(myStereoCameraRig[0]+".CameraMode", e=True, keyable=True)

	val = default_ConstrainedCameraAngleValue()
	cmds.addAttr(myStereoCameraRig[0], ln="ConstrainedCameraAngleValue", nn="Constrained Camera Angle Value", at="double", dv=val)
	cmds.setAttr(myStereoCameraRig[0]+".ConstrainedCameraAngleValue", e=True, keyable=True)
	
	#+++++++Film Translate
	cmds.addAttr(myStereoCameraRig[0], ln="AnimModeRenderMode", nn="Anim Mode/Render Mode", at="bool", dv=0)
	#cmds.setAttr(myStereoCameraRig[0]+".AnimModeRenderMode", e=True, keyable=True)
	
	#+++++++Far et Near Objects Plane (sur le noeud de Shape)
	cmds.addAttr(myStereoCameraRig[0]+"|"+myStereoCameraRig[0]+"CenterCamShape", ln="FarPlaneFrustum", at="bool", dv=1)
	cmds.setAttr(myStereoCameraRig[0]+"|"+myStereoCameraRig[0]+"CenterCamShape"+".FarPlaneFrustum", e=True, channelBox=True)

	cmds.addAttr(myStereoCameraRig[0]+"|"+myStereoCameraRig[0]+"CenterCamShape", ln="NearPlaneFrustum", at="bool", dv=0)
	cmds.setAttr(myStereoCameraRig[0]+"|"+myStereoCameraRig[0]+"CenterCamShape"+".NearPlaneFrustum", e=True, channelBox=True)
	
	cmds.addAttr(myStereoCameraRig[0]+"|"+myStereoCameraRig[0]+"CenterCamShape", ln="FarPlaneDistanceFrustum", at="double", min=0)
	cmds.addAttr(myStereoCameraRig[0]+"|"+myStereoCameraRig[0]+"CenterCamShape", ln="NearPlaneDistanceFrustum", at="double", min=0)

	#----------- Unlock de tx et ry des cameras Left et Right et casse les connexions sur ry
	cmds.setAttr(myStereoCameraRig[1]+".translate", lock=0)
	cmds.setAttr(myStereoCameraRig[1]+".rotate", lock=0)

	cmds.setAttr(myStereoCameraRig[2]+".translate", lock=0)
	cmds.setAttr(myStereoCameraRig[2]+".rotate", lock=0)
	
	cmds.disconnectAttr(myStereoCameraRig[0]+".stereoLeftAngle" , myStereoCameraRig[1]+".rotateY")
	cmds.disconnectAttr(myStereoCameraRig[0]+".stereoRightAngle" , myStereoCameraRig[2]+".rotateY")
	
	#----------- Break du le lien Stereo.filmBackOutPutLeft --> stereoCameraLeftShape.horizontalFilmOffset que l'on remplace par le lien stereo.filmOffsetLeftCam --> stereoCameraLeftShape.horizontalFilmOffset
	cmds.disconnectAttr(myStereoCameraRig[0]+".filmBackOutputLeft" , myStereoCameraRig[1]+".horizontalFilmOffset")
	cmds.disconnectAttr(myStereoCameraRig[0]+".filmBackOutputRight" , myStereoCameraRig[2]+".horizontalFilmOffset")
	
	cmds.connectAttr(myStereoCameraRig[0]+".filmOffsetLeftCam" , myStereoCameraRig[1]+".horizontalFilmOffset")
	cmds.connectAttr(myStereoCameraRig[0]+".filmOffsetRightCam" , myStereoCameraRig[2]+".horizontalFilmOffset")

	#----------- Connexion du scale de la CamCenter vers CamLeft et CamRight
	cmds.connectAttr(myStereoCameraRig[0]+".scale" , myStereoCameraRig[1]+".scale")
	cmds.connectAttr(myStereoCameraRig[0]+".scale" , myStereoCameraRig[2]+".scale")
	
	#----------- Connexion des "display options" de la CamCenterShape vers CamLeftShape et CamRightShape
	centerCamShape = myStereoCameraRig[0]+"|"+myStereoCameraRig[0]+"CenterCamShape"
	leftCamShape = myStereoCameraRig[1]+"|"+myStereoCameraRig[0]+"LeftShape"
	rightCamShape = myStereoCameraRig[2]+"|"+myStereoCameraRig[0]+"RightShape"
	
	for i in ['displayGateMask','displayGateMaskOpacity','displayGateMaskColor','displayFieldChart','displaySafeAction','displaySafeTitle','displayFilmPivot','overscan']:
		cmds.connectAttr(centerCamShape+"."+i , leftCamShape+"."+i)
		cmds.connectAttr(centerCamShape+"."+i , rightCamShape+"."+i)
	
	
	#----------------------ZPP
	#+++++++ Creation du locatorZPP
	myLocatorZPP = cmds.spaceLocator ( position=(0,0,0)) # Result: [u'Convergence_Plane_Locator'] # 
	
	#+++++++ connexion du rotate du locator pour qu'il soit toujours face a la camera
	print "connexion Rotate ZPP"
	cmds.connectAttr (myStereoCameraRig[0]+".rotate", myLocatorZPP[0]+".rotate", force=True)
	
	#+++++++ Parentage du locatorZPP
	cmds.parent (myLocatorZPP[0], myGroup)
	cmds.setAttr(myLocatorZPP[0]+".translateZ", -10)
	cmds.rename(myLocatorZPP[0], "Convergence_Plane_Locator")
	
	#+++++++ Ajout, renseignement et lock de l'attribut notes ZeroParallaxPlan
	cmds.addAttr (myGroup+"|"+"Convergence_Plane_Locator", ln="notes", dataType="string")
	cmds.setAttr (myGroup+"|"+"Convergence_Plane_Locator.notes", "ZeroParallaxPlan",type="string")
	cmds.setAttr (myGroup+"|"+"Convergence_Plane_Locator.notes", e=True, lock=True)
	
	#----------------------Frustum Near et Far
	create_3DSR1FrustumNode( myStereoCameraRig, myStereoCameraRig[0], "stereoFarPlane", "FOP")
	create_3DSR1FrustumNode( myStereoCameraRig, myStereoCameraRig[0], "stereoNearPlane", "NOP")

	
	#----------------------Parentage des cameras au groupe
	cmds.parent (myStereoCameraRig,myGroup)
	
	
	#+++++++ Affichage du Zero Parallax Plane
	cmds.setAttr(myGroup+myStereoCameraRig[0]+"|"+myStereoCameraRig[0]+"CenterCamShape.zeroParallaxPlane", 1)





	#----------------------FOP
	#+++++++ Creation du locatorLointains
	myLocatorFOP = cmds.spaceLocator ( position=(0,0,0)) 
	cmds.parent (myLocatorFOP[0], myGroup)
	cmds.setAttr(myLocatorFOP[0]+".translateZ", -800)
	cmds.rename(myLocatorFOP[0], "Far_Plane_Locator")
	
	#+++++++ Ajout, renseignement et lock de l'attribut notes FarObjectsPlan
	cmds.addAttr (myGroup+"|"+"Far_Plane_Locator", ln="notes", dataType="string")
	cmds.setAttr (myGroup+"|"+"Far_Plane_Locator.notes", "FarObjectsPlan",type="string")
	cmds.setAttr (myGroup+"|"+"Far_Plane_Locator.notes", e=True, lock=True)
	
	#+++++++ connexion du rotate du locator pour qu'il soit toujours face a la camera
	cmds.connectAttr ("|"+myGroup+"|"+myStereoCameraRig[0]+".rotate", "|"+myGroup+"|"+"Far_Plane_Locator.rotate", force=True)

	
	
	#----------------------NOP
	#+++++++ Creation du locatorProches
	myLocatorNOP = cmds.spaceLocator ( position=(0,0,0)) 
	cmds.parent (myLocatorNOP[0], myGroup)
	cmds.setAttr(myLocatorNOP[0]+".translateZ", -3)
	cmds.rename(myLocatorNOP[0], "Near_Plane_Locator")
	
	#+++++++ Ajout, renseignement et lock de l'attribut notes NearObjectsPlan
	cmds.addAttr (myGroup+"|"+"Near_Plane_Locator", ln="notes", dataType="string")
	cmds.setAttr (myGroup+"|"+"Near_Plane_Locator.notes", "NearObjectsPlan",type="string")
	cmds.setAttr (myGroup+"|"+"Near_Plane_Locator.notes", e=True, lock=True)
	
	#+++++++ connexion du rotate du locator pour qu'il soit toujours face a la camera
	cmds.connectAttr ("|"+myGroup+"|"+myStereoCameraRig[0]+".rotate", "|"+myGroup+"|"+"Near_Plane_Locator.rotate", force=True)
	
	
	#----------- Creation du Node 3DSR1
	#if cmds.pluginInfo(pluginName, query=True,  loaded=True ) == False:
	#	print 'Chargement du plugin 3DSR1'
	#	cmds.loadPlugin(pluginName)
	create_calcul_node (myGroup+"|"+myStereoCameraRig[0])
			
	if myStereoCameraRig[0][0]=="|":
		absoluteNameStereoCameraRig = "|"+myGroup+myStereoCameraRig[0]
	else:
		absoluteNameStereoCameraRig = "|"+myGroup+"|"+myStereoCameraRig[0]
		
	#---------- Appel de la fonction AutoFar
	autoFarObjectsDistanceFn(absoluteNameStereoCameraRig)
	
	return (absoluteNameStereoCameraRig)


#---------------------------------------------------------------------------------------------
def delete_3DSR1rig(m_cam_stereo):
	import maya
	import os
	#----------- Load du script Camera_Deletion_UserScript_3DSR1.py
	deletion_script_loaded = False
	path = getReal3DSR1Path()
	try:
		code_file = open(os.path.join(path, "Camera_Deletion_UserScript_3DSR1.py").replace("\\", "/"))
		exec(code_file)
		code_file.close()
		deletion_script_loaded = True
	except IOError:
		pass

	if not deletion_script_loaded:
		try:
			maya.mel.eval('warning "The file Camera_Deletion_UserScript_3DSR1.py was not found in any directory referenced by the PYTHONPATH environment variable.";')
		finally:
			pass
	else : 	
		# execution du script utilisateur
		rig_3dsr1_deletion_UserFn()

	# suppression du rig
	myParent = cmds.listRelatives(m_cam_stereo, p=True, path=True)
	cmds.delete(myParent)

	
#---------------------------------------------------------------------------------------------
def create_3DSR1FrustumNode( mainCam, parent, frustumName, plane):
	""" creee un stereoCamera frustum node a partir de <mainCam> ([u'stereoCamera', u'stereoCameraLeft', u'stereoCameraRight']), sous le node <parent>, avec le nom <frustumName>, pour le <plane> designe (NOP ou FOP) """
	#creation du node
	frustum = cmds.createNode( 'stereoRigFrustum', name=frustumName, parent=parent )
	for attr in [ 'localPositionX', 'localPositionY', 'localPositionZ','localScaleX', 'localScaleY', 'localScaleZ' ] :
		cmds.setAttr( frustum + '.' + attr, channelBox=False )
	
	#connections communes quelque soit le <plane>
	cmds.connectAttr(mainCam[0]+"|"+mainCam[0]+"CenterCamShape.message", frustum+".centerCamera" )
	cmds.connectAttr(mainCam[1]+".message", frustum+".leftCamera" )
	cmds.connectAttr(mainCam[2]+".message", frustum+".rightCamera" )
	
	#connection du node si <plane> vaut FOP
	if plane=="FOP":
		cmds.connectAttr(mainCam[0]+"|"+mainCam[0]+"CenterCamShape.FarPlaneFrustum", frustum+".zeroParallaxPlane" )
		cmds.connectAttr(mainCam[0]+"|"+mainCam[0]+"CenterCamShape.FarPlaneDistanceFrustum", frustum+".zeroParallax" )
		cmds.setAttr(frustum+".zeroParallaxColor", 0,1,0)
		
	#connection du node si <plane> vaut NOP
	elif plane=="NOP":
		cmds.connectAttr(mainCam[0]+"|"+mainCam[0]+"CenterCamShape.NearPlaneFrustum", frustum+".zeroParallaxPlane" )
		cmds.connectAttr(mainCam[0]+"|"+mainCam[0]+"CenterCamShape.NearPlaneDistanceFrustum", frustum+".zeroParallax" )
		cmds.setAttr(frustum+".zeroParallaxColor", 0,0,1)

	return frustum

