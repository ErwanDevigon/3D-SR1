# Copyright (C) 2009-2026 Erwan Devigon
# (formerly SARL Supamonks)
#
# SPDX-License-Identifier: MIT


#stereo_rig_GUY_100901_v5h.py
#print "_______version du script : stereo_rig_GUY_100901_v5h.py_______ "

# HISTORY
# Camera left et right en coordonne absolues
# La liste des attributs de CameraShape a connecter entre CamRef et CamCentrale est propre
# Ajout des connexions pour le RotateY et le RotateAxisY des CamLeft et CamRight
# Gere les noms de groupes pour les elements du rig 3DSR1
# On ajoute une fonction cassant les connexions pour les cas ou l'on veut juste liberer un rig 3DSR1 d'une cam Ref
# On rajoute la fonction de Shift du ZeroParallax en mode "useLocator"
# Le locator est desormais contraint en orientation dans le script de creation de camera
# 4b:Plug des "display options" de la cam ref vers cam centrale, puis de la cam centrale vers les cams left & right.
# 4c:Plug de RefCam.scaleZ dans le node 3DSR1
# 4c:Fonction permettant de recuperer le node st3DSR1 a partir de la cam centrale
# 4d:Unplug des "display options" de la cam ref vers cam centrale
# 4d:ajout de l'attribut cache "ZPPDistance" servant pour le monitoring
# 5a:ajout des liens relatifs aux locators Near et Far Objects
# 5a:fonction pour recuperer le NOP Locator a partir d'une cam stereo
# 5a:fonction pour recuperer le FOP Locator a partir d'une cam stereo
# 5b:connexions des outputs 23 et 24 sur CenterCamShape.FarPlaneDistanceFrustum et CenterCamShape.NearPlaneDistanceFrustum
# 5c:connexion de CameraMode dans l'input 4 ET 6 du node 3DSR1
# 5c:load du plugin DecomposeMatrix
# 5c:mise a jour de Disconnect Stereo From Ref pour prendre en compte le Node DecomposeMatrix
# 5d:changement des connexion sur le NOP et FOP distance (in23,in24 -> in25,in26)
# 5d:modification de connect_stereo_to_ref pour que les node d'animation connectes a la RefCamShape ne soient pas dupliques sur StereoCamShape
# 5f: utilise le plugin compile en C++
# 5g: ajout de get_selected_Ref
# 5h: nouveau nom des attributs


# script a loader avec la supaStereoCam, pour permettre de lier le rig stereo a d'autres camera reference
#

import maya.cmds as cmds
import maya
import math

#----------- Loader le plugin stereo inclu dans Maya
cmds.loadPlugin( 'stereoCamera' , quiet=True)


#----------------------------------------------------------------------------------------------------------------------------------------------------------
#________________________ Liste des cams Ref & Stereo ________________________
#----------------------------------------------------------------------------------------------------------------------------------------------------------

def longNameOf(obj):
	""" renvoie le nom absolu (commencant par un '|') de l'objet passe en parametre """ 
	if obj!="" and cmds.objExists(obj):
		longNames = cmds.ls(obj, long=True)
		if len(longNames)==1:
			result = longNames[0]
	return result

def lister_cam_ref():
	""" renvoie la liste des cameras pouvant servir de camera reference dans une shape. Les element renvoyes correspondent au TransformNode des cameras"""
	
	liste_cam_persp = cmds.listCameras (p=True)
	liste_cam_ref = []
	for i in liste_cam_persp:
		#on ne veut pas des noeuds stereoRig
		if cmds.nodeType(i) != 'stereoRigCamera':
			#on ne veut pas des noeuds de shape d'un stereoRig
			if cmds.nodeType(i) == 'camera':#si la camera selectionnee est un noeud de Shape, on fait le test sur son noeud de transform
				temp=cmds.listRelatives(i, parent=True, path=True)
				if temp != None:
					if cmds.nodeType(temp[0]) == 'transform': #on verifie que le noeud parent est bien un noeud de transform
						i=temp[0] #on remplace le noeud de shape par son noeud de transform pour la suite des tests
			
			inputOnTx = cmds.listConnections(i+".translateX", d=0)
			if inputOnTx != None:
				if (cmds.nodeType(inputOnTx) != 'stereoRigTransform') and (cmds.nodeType(inputOnTx) !='st3DSR1Node'):
					liste_cam_ref.append (i)
			else:
				liste_cam_ref.append(i)
	return liste_cam_ref

				
def lister_cam_stereo():
	""" renvoie la liste des cameras Stereo d'une scene """
	liste_cam_stereo = cmds.ls(type = 'stereoRigTransform', long=True)
	return liste_cam_stereo
	
def lister_cam_3DSR1():
	""" renvoie la liste des rig 3DSR1 d'une scene """
	liste_cam_3DSR1 = []
	liste_cam_stereo = lister_cam_stereo()
	for i in liste_cam_stereo:
		if cmds.listConnections (i, type='st3DSR1Node', s=0) != None:
			liste_cam_3DSR1.append(i)
	return liste_cam_3DSR1
		


#----------------------------------------------------------------------------------------------------------------------------------------------------------
#______________ Recuperer le ShapeNode a partir du TransformNode______________
#----------------------------------------------------------------------------------------------------------------------------------------------------------

def get_camera_shapeNode(m_cam_transform):
	""" renvoie le ShapeNode d'une camera a partir de son TransformNode """
	result =''
	myNodeType = cmds.nodeType(m_cam_transform)
	if myNodeType == 'transform' :
		list_children = cmds.listRelatives(m_cam_transform, children=True,  fullPath=True)
		if list_children != None:
			for i in list_children : 
				if cmds.nodeType(i) == 'camera':
					result = i
					break
		else:
			print "No children, so no relative ShapeNode"

	elif myNodeType == 'stereoRigTransform':
		list_children = cmds.listRelatives(m_cam_transform, children=True,  fullPath=True)
		if list_children != None:
			for i in list_children : 
				if cmds.nodeType(i) == 'stereoRigCamera':
					result = i
					break
		else:
			print "No children, so no relative ShapeNode"

	else:
		raise ValueError, "Le node en parametre n'est ni un TransformNode ni un stereoRigCamera"
		
	return result
	
#-----------------------------------------------------------------------------
#______________ Recuperer le ZPP Locator a partir d'une cam stereo________________
#-----------------------------------------------------------------------------

def get_ZPP_locator(m_cam):
	""" renvoie le ZPPLocator TransfromNode d'un rig 3DSR1 a partir du nom de la camera stereo du rig """
	result =''
	myParent = cmds.listRelatives(m_cam, p=True, path=True)
	if myParent != None:
		liste_locators = cmds.listRelatives(myParent, c=True, allDescendents=True, type='locator', fullPath=True)
		for i in liste_locators:
			if cmds.nodeType(i)=='locator': 
				try : 
					transformNode = cmds.listRelatives(i, parent=True, fullPath=True)[0] #on renvoit le TransformNode du Locator
					if cmds.getAttr(transformNode+".notes")=="ZeroParallaxPlan":
						result = transformNode
						break
				except:
					print "Pas de locator dans le rig"
	else:
		liste_locators = cmds.listRelatives(m_cam, c=True, allDescendents=True, type='locator', fullPath=True)
		for i in liste_locators:
			if cmds.nodeType(i)=='locator':
				try : 
					transformNode = cmds.listRelatives(i, parent=True, fullPath=True)[0] #on renvoit le TransformNode du Locator
					if cmds.getAttr(transformNode+".notes")=="ZeroParallaxPlan":
						result = transformNode
						break
				except:
					print "Pas de locator dans le rig"
	return result
	
#-----------------------------------------------------------------------------
#______________ Recuperer le FOP Locator a partir d'une cam stereo________________
#-----------------------------------------------------------------------------

def get_FOP_locator(m_cam):
	""" renvoie le FOPLocator TransfromNode d'un rig 3DSR1 a partir du nom de la camera stereo du rig """
	result =''
	myParent = cmds.listRelatives(m_cam, p=True, path=True)
	if myParent != None:
		liste_locators = cmds.listRelatives(myParent, c=True, allDescendents=True, type='locator', fullPath=True)
		for i in liste_locators:
			if cmds.nodeType(i)=='locator': 
				try : 
					transformNode = cmds.listRelatives(i, parent=True, fullPath=True)[0] #on renvoit le TransformNode du Locator
					if cmds.getAttr(transformNode+".notes")=="FarObjectsPlan":
						result = transformNode
						break
				except:
					print "Pas de locator dans le rig"
	else:
		liste_locators = cmds.listRelatives(m_cam, c=True, allDescendents=True, type='locator', fullPath=True)
		for i in liste_locators:
			if cmds.nodeType(i)=='locator':
				try : 
					transformNode = cmds.listRelatives(i, parent=True, fullPath=True)[0] #on renvoit le TransformNode du Locator
					if cmds.getAttr(transformNode+".notes")=="FarObjectsPlan":
						result = transformNode
						break
				except:
					print "Pas de locator dans le rig"
	return result
	
	
#-----------------------------------------------------------------------------
#______________ Recuperer le NOP Locator a partir d'une cam stereo________________
#-----------------------------------------------------------------------------

def get_NOP_locator(m_cam):
	""" renvoie le NOPLocator TransfromNode d'un rig 3DSR1 a partir du nom de la camera stereo du rig """
	result =''
	myParent = cmds.listRelatives(m_cam, p=True, path=True)
	if myParent != None:
		liste_locators = cmds.listRelatives(myParent, c=True, allDescendents=True, type='locator', fullPath=True)
		for i in liste_locators:
			if cmds.nodeType(i)=='locator': 
				try : 
					transformNode = cmds.listRelatives(i, parent=True, fullPath=True)[0] #on renvoit le TransformNode du Locator
					if cmds.getAttr(transformNode+".notes")=="NearObjectsPlan":
						result = transformNode
						break
				except:
					print "Pas de locator dans le rig"
	else:
		liste_locators = cmds.listRelatives(m_cam, c=True, allDescendents=True, type='locator', fullPath=True)
		for i in liste_locators:
			if cmds.nodeType(i)=='locator':
				try : 
					transformNode = cmds.listRelatives(i, parent=True, fullPath=True)[0] #on renvoit le TransformNode du Locator
					if cmds.getAttr(transformNode+".notes")=="NearObjectsPlan":
						result = transformNode
						break
				except:
					print "Pas de locator dans le rig"
	return result


#-----------------------------------------------------------------------------
#____________ Recuperer le node st3DSR1 a partir d'une cam stereo_____________
#-----------------------------------------------------------------------------

def get_st3DSR1Node(m_cam):
	""" renvoie le st3DSR1 Node d'un rig 3DSR1 a partir du nom de la camera stereo du rig """
	result=''
	liste_inputs = cmds.listConnections( m_cam+".ConvergencePlaneShift",source = 0)
	for node in liste_inputs:
		if cmds.nodeType (node)=='st3DSR1Node':
			result=node
	if result =='':
		raise UserWarning, "Cannot get st3DSR1 Node from selected center camera"
	return result
	
#-----------------------------------------------------------------------------
#____________ Recupere la CamRef a laquelle le 3DSR1 est associee_____________
#-----------------------------------------------------------------------------

def get_selected_Ref(m_cam):
	""" recupere la CamRef a laquelle le 3DSR1 est associee """
	
	associated_decomposeMatrix = cmds.listConnections (m_cam+'.scale', d=0)
	if (associated_decomposeMatrix!=None):#si il y a un input
		associated_decomposeMatrix = associated_decomposeMatrix[0]
		if (cmds.nodeType(associated_decomposeMatrix)!="decomposeMatrix"): #si l'input n'est pas un node DecomposeMatrix
			#print "No associated Reference Camera."
			return 'NONE'
		else: #l'input est un node DecomposeMatrix
			associated_ref_cam = cmds.listConnections (associated_decomposeMatrix+'.inputMatrix', d=0)
			if (associated_ref_cam != None):
				try :
					return associated_ref_cam[0]
					#print "Associated camera : %s" %_selectedRefCam				
				except :
					"Reference Camera not in list"

			else : #la camera 3DSR1 n'est associee a aucune Camera Reference
				#print "No associated Reference Camera."
				return 'NONE'
	else: #s'il n'y a pas d'input
		#print "No associated Reference Camera."
		return 'NONE'
	

#----------------------------------------------------------------------------------------------------------------------------------------------------------
#__________________ Connection d'une camera Stereo a une camera Ref __________
#----------------------------------------------------------------------------------------------------------------------------------------------------------

def connect_stereo_to_ref(m_cam_stereo, m_cam_ref):
	""" connecte un rig 3DSR1 m_cam_stereo a une camera reference m_cam_ref """
	
	""" Connexion des noeuds de Transform """
	#----------------------------------------
	# charge le plugin decomposeMatrix
	if cmds.pluginInfo("decomposeMatrix", query=True,  loaded=True ) == False:
		print "Chargement du plugin decomposeMatrix"
		cmds.loadPlugin("decomposeMatrix")

	# cree le node decomposeMatrix
	myDecomposeMatrixNode = cmds.createNode("decomposeMatrix")
	
	# connexion camRef -> decomposeMatrixNode
	cmds.connectAttr(m_cam_ref+".worldMatrix[0]", myDecomposeMatrixNode+".inputMatrix",force=True)

	# connexion decomposeMatrixNode -> m_cam_stereo
	cmds.connectAttr(myDecomposeMatrixNode+".outputTranslate", m_cam_stereo+".translate",force=True)
	cmds.connectAttr(myDecomposeMatrixNode+".outputRotate", m_cam_stereo+".rotate",force=True)
	cmds.connectAttr(myDecomposeMatrixNode+".outputScale", m_cam_stereo+".scale",force=True)
	cmds.connectAttr(myDecomposeMatrixNode+".outputShear", m_cam_stereo+".shear",force=True)
			

	""" Connexion des attributs des noeuds de Shape """
	#--------------------------------------------------
	stereo_centerCam_shape = get_camera_shapeNode(m_cam_stereo)
	ref_cam_shape = get_camera_shapeNode(m_cam_ref)
	# Recuperation du nom des camShape Left et Right
	m_cam_left = cmds.listConnections(m_cam_stereo+".filmOffsetLeftCam", s=0)[0]
	m_cam_right = cmds.listConnections(m_cam_stereo+".filmOffsetRightCam", s=0)[0]
	stereo_leftCam_shape = get_camera_shapeNode(m_cam_left)
	stereo_rightCam_shape = get_camera_shapeNode(m_cam_right)
	my3DSR1Node = get_st3DSR1Node(m_cam_stereo)
	
	# Connexion des attributs pour la CameraCenterShape
	listAllAttr = ['focalLength','farClipPlane','nearClipPlane','filmFit','shutterAngle','focusDistance','fStop','lensSqueezeRatio','horizontalFilmAperture','verticalFilmAperture']
		
	for i in listAllAttr:
		try:
			cmds.connectAttr(ref_cam_shape+"."+i, stereo_centerCam_shape+"."+i,force=True)
		except:
			print "connexion non faite sur %s"%i


	""" Connexion des inputs de CamRefShape sur StereoCamLeftShape et StereoCamRightRshape """
	#-----------------------------------------------------
	
	# Recuperation des inputs de CamRefShape que l'on plug sur CamStereoLeftShape et CamStereoRightShape
	list_input_ref = cmds.listConnections( ref_cam_shape,destination=0,connections=1,skipConversionNodes=1,plugs=1)
	list_input_left = cmds.listConnections(stereo_leftCam_shape, destination=0, connections=1,plugs=1)
	list_input_right = cmds.listConnections(stereo_rightCam_shape, destination=0, connections=1,plugs=1)
	list_to_keep = [longNameOf(m_cam_stereo),stereo_centerCam_shape,ref_cam_shape,my3DSR1Node] #on va garder les connexions deja existantes avec StereoCam, StereoCamShape, RefCamShape, et my3DSR1Node
	
	# on casse les connexions existantes sur CamStereoLeftShape 
	for i in range(0,len(list_input_left),2):
		node_in = longNameOf(list_input_left[i+1].split(".")[0])
		if node_in not in list_to_keep:
			cmds.disconnectAttr(list_input_left[i+1], list_input_left [i] )
	
	# on casse les connexions existantes sur CamStereoRightShape
	for i in range(0,len(list_input_right),2):
		node_in = longNameOf(list_input_right[i+1].split(".")[0])
		if node_in not in list_to_keep:
			cmds.disconnectAttr(list_input_right[i+1], list_input_right [i] )
	
	# on duplique les input de la cameraRefShape sur CamStereoLeftShape et CamStereoRightShape
	if list_input_ref != None:
		for i in range(0,len(list_input_ref),2):
			node_in = list_input_ref[i+1].split('.')[0]
			out= list_input_ref[i].split('.')[1]
			if cmds.nodeType(node_in)!="animCurveTU": #on ne veut pas dupliquer les connexions venant de nodes d'animation
				try:
					cmds.connectAttr (list_input_ref[i+1], stereo_leftCam_shape+"."+out,force=True)
					cmds.connectAttr (list_input_ref[i+1], stereo_rightCam_shape+"."+out,force=True)
				except:
					print "connexion non faite sur %s"%out
	
	

#--------------------------------------------------------------------------------
#________________ Deconnection d'une camera Stereo et d'une camera Ref __________
#--------------------------------------------------------------------------------

def disconnect_stereo_from_ref(m_cam_stereo,m_cam_ref):
	""" deconnecte un rig 3DSR1 m_cam_stereo d'une camera Ref m_cam_ref """
	
	""" Deconnexion des noeuds de Transform """
	#----------------------------------------
	associated_decomposeMatrix = cmds.listConnections (m_cam_stereo+'.scale', d=0)
	cmds.delete(associated_decomposeMatrix)

			
	""" Deconnexion des attributs des noeuds de Shape """
	#--------------------------------------------------
	stereo_centerCam_shape = get_camera_shapeNode(m_cam_stereo)
	ref_cam_shape = get_camera_shapeNode(m_cam_ref)
	m_cam_left = cmds.listConnections(m_cam_stereo+".filmOffsetLeftCam", s=0)[0]
	m_cam_right = cmds.listConnections(m_cam_stereo+".filmOffsetRightCam", s=0)[0]
	stereo_leftCam_shape = get_camera_shapeNode(m_cam_left)
	stereo_rightCam_shape = get_camera_shapeNode(m_cam_right)
	
	# Deconnexion des attributs pour la CameraCenterShape
	listAllAttr = ['focalLength','farClipPlane','nearClipPlane','filmFit','shutterAngle','focusDistance','fStop','lensSqueezeRatio','horizontalFilmAperture','verticalFilmAperture']
	for i in listAllAttr:
		try:
			cmds.disconnectAttr(ref_cam_shape+"."+i, stereo_centerCam_shape+"."+i)
		except:
			print "deconnexion non faite sur %s"%i




#----------------------------------------------------------------------------------------------------------------------------------------------------------
#_______________ Creation du noeud de calcul et de ses connections ___________
#----------------------------------------------------------------------------------------------------------------------------------------------------------

def create_calcul_node (m_cam_stereo):
	""" lance le plugin qui cree le noeud de calcul, et fait les connections entre ce noeud et le reste de la scene"""
	# charge le plugin 3DSR1
	#if cmds.pluginInfo(pluginName, query=True,  loaded=True ) == False:
	#	print "Chargement du plugin 3DSR1"
	#	cmds.loadPlugin(pluginName)
 	
 	# cree le node 3DSR1
 	my3DSR1Node = cmds.createNode("st3DSR1Node")
 	
 	
 	# recupere les noms des noeuds StereoCenterCamShape, StereoCamLeft, StereoCamRight, et Locator
 	stereo_centerCam_shape = get_camera_shapeNode(m_cam_stereo)
 	m_cam_left = cmds.listConnections(m_cam_stereo+".filmOffsetLeftCam", s=0)[0]
	m_cam_right = cmds.listConnections(m_cam_stereo+".filmOffsetRightCam", s=0)[0]
	stereo_leftCam_shape = get_camera_shapeNode(m_cam_left)
	stereo_rightCam_shape = get_camera_shapeNode(m_cam_right)
	myZPPLocator = get_ZPP_locator(m_cam_stereo)
	myFOPLocator = get_FOP_locator(m_cam_stereo)
	myNOPLocator = get_NOP_locator(m_cam_stereo)
	
 	
 	# fait les connexions input
 	cmds.connectAttr (m_cam_stereo+".FarPlaneManualValue", my3DSR1Node +".input1",force=True)
 	cmds.connectAttr (m_cam_stereo+".StereoManagementOffset", my3DSR1Node +".input2",force=True)
 	cmds.connectAttr (m_cam_stereo+".NearPlaneUseSafeZone", my3DSR1Node +".input3",force=True)
 	cmds.connectAttr (m_cam_stereo+".CameraMode", my3DSR1Node +".input4",force=True)
 	cmds.connectAttr (m_cam_stereo+".StereoMode", my3DSR1Node +".input5",force=True)
 	cmds.connectAttr (m_cam_stereo+".CameraMode", my3DSR1Node +".input6",force=True)
 	cmds.connectAttr (m_cam_stereo+".ConstrainedCameraAngleValue", my3DSR1Node +".input7",force=True)
 	cmds.connectAttr (stereo_centerCam_shape+".horizontalFilmAperture", my3DSR1Node +".input8",force=True)
	cmds.connectAttr (stereo_centerCam_shape+".focalLength", my3DSR1Node +".input9",force=True)
	cmds.connectAttr (m_cam_stereo+".scaleX", my3DSR1Node +".input10",force=True)
	cmds.connectAttr (m_cam_stereo+".ConvergencePlaneUseLocator", my3DSR1Node +".input11",force=True)
	cmds.connectAttr (m_cam_stereo+".ConvergencePlaneManualValue", my3DSR1Node +".input12",force=True)
	cmds.connectAttr (m_cam_stereo+".translateX", my3DSR1Node +".input13",force=True)
	cmds.connectAttr (m_cam_stereo+".translateY", my3DSR1Node +".input14",force=True)
	cmds.connectAttr (m_cam_stereo+".translateZ", my3DSR1Node +".input15",force=True)
	cmds.connectAttr (m_cam_stereo+".rotateX", my3DSR1Node +".input16",force=True)
	cmds.connectAttr (m_cam_stereo+".rotateY", my3DSR1Node +".input17",force=True)
	cmds.connectAttr (m_cam_stereo+".rotateZ", my3DSR1Node +".input18",force=True)
	cmds.connectAttr (myZPPLocator+".translateX", my3DSR1Node +".input19",force=True)
	cmds.connectAttr (myZPPLocator+".translateY", my3DSR1Node +".input20",force=True)
	cmds.connectAttr (myZPPLocator+".translateZ", my3DSR1Node +".input21",force=True)
	cmds.connectAttr (m_cam_stereo+".NearPlaneManualValue", my3DSR1Node +".input22",force=True)
	cmds.connectAttr (m_cam_stereo+".NearObjectsMaxOffset", my3DSR1Node +".input23",force=True)
	cmds.connectAttr (m_cam_stereo+".ConvergencePlaneShift", my3DSR1Node +".input24",force=True)
	cmds.connectAttr (m_cam_stereo+".scaleZ", my3DSR1Node +".input25",force=True)
	cmds.connectAttr (m_cam_stereo+".AnimModeRenderMode", my3DSR1Node +".input26",force=True)
	cmds.connectAttr (myFOPLocator+".translateX", my3DSR1Node +".input27",force=True)
	cmds.connectAttr (myFOPLocator+".translateY", my3DSR1Node +".input28",force=True)
	cmds.connectAttr (myFOPLocator+".translateZ", my3DSR1Node +".input29",force=True)
	cmds.connectAttr (m_cam_stereo+".FarPlaneUseLocator", my3DSR1Node +".input30",force=True)
	cmds.connectAttr (m_cam_stereo+".FarPlaneShift", my3DSR1Node +".input31",force=True)
	cmds.connectAttr (myNOPLocator+".translateX", my3DSR1Node +".input32",force=True)
	cmds.connectAttr (myNOPLocator+".translateY", my3DSR1Node +".input33",force=True)
	cmds.connectAttr (myNOPLocator+".translateZ", my3DSR1Node +".input34",force=True)
	cmds.connectAttr (m_cam_stereo+".NearPlaneUseLocator", my3DSR1Node +".input35",force=True)
	cmds.connectAttr (m_cam_stereo+".NearPlaneManualValue", my3DSR1Node +".input36",force=True)
	cmds.connectAttr (m_cam_stereo+".NearPlaneShift", my3DSR1Node +".input37",force=True)	

 	
 	# fait les connexions output
 	cmds.connectAttr (my3DSR1Node+".output1", stereo_centerCam_shape +".stereo",force=True)
	cmds.connectAttr (my3DSR1Node+".output2", stereo_centerCam_shape +".interaxialSeparation",force=True)
 	cmds.connectAttr (my3DSR1Node+".output3", m_cam_left +".translateX",force=True)
 	cmds.connectAttr (my3DSR1Node+".output4", m_cam_right +".translateX",force=True)
 	cmds.connectAttr (my3DSR1Node+".output5", stereo_centerCam_shape +".filmOffsetLeftCam",force=True)
 	cmds.connectAttr (my3DSR1Node+".output6", stereo_centerCam_shape +".filmOffsetRightCam",force=True)
 	cmds.connectAttr (my3DSR1Node+".output7", m_cam_left +".rotateAxisY",force=True)
 	cmds.connectAttr (my3DSR1Node+".output8", m_cam_right +".rotateAxisY",force=True)
 	cmds.connectAttr (my3DSR1Node+".output9", stereo_centerCam_shape +".zeroParallax",force=True)
	cmds.connectAttr (my3DSR1Node+".output10", m_cam_left +".translateY",force=True)
 	cmds.connectAttr (my3DSR1Node+".output11", m_cam_right +".translateY",force=True)
 	cmds.connectAttr (my3DSR1Node+".output12", m_cam_left +".translateZ",force=True)
 	cmds.connectAttr (my3DSR1Node+".output13", m_cam_right +".translateZ",force=True)
 	cmds.connectAttr (my3DSR1Node+".output14", m_cam_left +".rotateX",force=True)
 	cmds.connectAttr (my3DSR1Node+".output15", m_cam_right +".rotateX",force=True)
 	cmds.connectAttr (my3DSR1Node+".output16", m_cam_left +".rotateZ",force=True)
 	cmds.connectAttr (my3DSR1Node+".output17", m_cam_right +".rotateZ",force=True)
 	cmds.connectAttr (my3DSR1Node+".output18", m_cam_left +".rotateY",force=True)
 	cmds.connectAttr (my3DSR1Node+".output19", m_cam_right +".rotateY",force=True)
 	cmds.connectAttr (my3DSR1Node+".output20", stereo_leftCam_shape +".filmTranslateH",force=True)
 	cmds.connectAttr (my3DSR1Node+".output21", stereo_rightCam_shape +".filmTranslateH",force=True)
 	cmds.connectAttr (my3DSR1Node+".output25", stereo_centerCam_shape +".FarPlaneDistanceFrustum",force=True)
 	cmds.connectAttr (my3DSR1Node+".output26", stereo_centerCam_shape +".NearPlaneDistanceFrustum",force=True)
 	# lock les attributs de monitoring non bloques
 	cmds.setAttr(stereo_centerCam_shape+".FarPlaneDistanceFrustum", e=True, lock=True)
	cmds.setAttr(stereo_centerCam_shape+".NearPlaneDistanceFrustum", e=True, lock=True)





#----------------------------------------------------------------------------------------------------------------------------------------------------------
#_______________ Fonction AutoFarObjectsDistance ___________
#----------------------------------------------------------------------------------------------------------------------------------------------------------

	
def autoFarObjectsDistanceFn(selected3DSR1Cam):
	""" calcule la distance des lointains en fonction de tous les objets presents dans la scene """
	selectAllScene = cmds.ls( geometry=1)
	listToRemove = cmds.ls(exactType="locator")
	listToRemove.extend(cmds.ls(exactType="stereoRigFrustum"))
	
	finalList = [x for x in selectAllScene if x not in listToRemove]
	#on ajoute la camera a la liste
	finalList.append(selected3DSR1Cam)
	#print "all objects", finalList
	if finalList ==[selected3DSR1Cam]: #si il n'y a que la camera
		maxDistance = 800
	elif len(finalList)==2: #si il n'y a qu'un objet en plus de la camera, on met le Far 2 fois plus loin
		bBox = cmds.exactWorldBoundingBox(finalList , ignoreInvisible=True)
		AB=bBox[3] - bBox[0]
		BC=bBox[5] - bBox[2]
		CD=bBox[4] - bBox[1]
		maxDistance = 2*math.sqrt(AB*AB + BC*BC + CD*CD)
	elif finalList ==[]: #si la liste vide
		maxDistance = 800
	else : #si la liste contient plusieurs objets en plus de la camera
		bBox = cmds.exactWorldBoundingBox(finalList , ignoreInvisible=True)
		AB=bBox[3] - bBox[0]
		BC=bBox[5] - bBox[2]
		CD=bBox[4] - bBox[1]
		maxDistance = math.sqrt(AB*AB + BC*BC + CD*CD)
	cmds.setAttr (selected3DSR1Cam+".FarPlaneManualValue",maxDistance)
	

#----------------------------------------------------------------------------------------------------------------------------------------------------------
#_______________ Fonction HeadsUpDisplay sur RENDER MODE et ANIM MODE ___________
#----------------------------------------------------------------------------------------------------------------------------------------------------------

def create3DSR1HUD():
	""" Fonction a appeler lorsque le bouton RENDER MODE est presse """
	if not cmds.headsUpDisplay('HUD3DSR1', exists=True):
		freeBlock = cmds.headsUpDisplay(nfb=0) #in section 0
		cmds.headsUpDisplay( 'HUD3DSR1', label='Inaccurate view in RENDER MODE. Switch to ANIM MODE in 3D-SR1 Interface', s=2, b=freeBlock, ba='right')
		maya.mel.eval('warning "You must use RENDER MODE when rendering parallel stereo cameras.";')
		maya.mel.eval('warning "When RENDER MODE is on, the display in the viewport is not accurate.";')


def delete3DSR1HUD():
	""" Fonction a appeler lorsque le bouton ANIM MODE est presse """
	if cmds.headsUpDisplay('HUD3DSR1', exists=True):
		cmds.headsUpDisplay( 'HUD3DSR1', rem=True)



	
	
#----------------------------------------------------------------------------------------------------------------------------------------------------------
#_______________ Fonction getSceneName ___________
#----------------------------------------------------------------------------------------------------------------------------------------------------------

def getSceneName():
	""" retourne le nom de la scene courante """
	result = cmds.file( q=True,  sceneName=True, shortName=True)
	return result
	
	

#-------------------------------------------------------------------------------------------------------------------------------------------
#________________________ MAIN ________________________________
#-------------------------------------------------------------------------------------------------------------------------------------------

#pour utilisation

"""
lister_cam_ref()
lister_cam_stereo()

connect_stereo_to_ref (liste_cam_stereo[0],liste_cam_ref[0])

create_calcul_node (liste_cam_stereo[0])
"""
