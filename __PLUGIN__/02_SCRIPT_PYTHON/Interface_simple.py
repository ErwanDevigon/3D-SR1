# Copyright (C) 2009-2026 Erwan Devigon
# (formerly SARL Supamonks)
#
# SPDX-License-Identifier: MIT

# INTERFACE SIMPLE 3DSR1
#

#
# VERSION : 1f

# HISTORY : 
# Suprression du control "new locator distance" et du scriptjob associe
# Ajout du control "ZeroParallax fine shift" permettant de deplacer legerement le ZPP en mode "use locator"
# 0m:Lorsque l'on recoche "use locator", le locator vient se placer en fonction de la distance manuelle rentree dans le control "Zero Parallax Distance Value"
# 0m:Grisement du "decalage des lointains" lorsque le mode est different de "custom"
# 0n:UseLocator change de CheckBox a attrControlGrp
# 0n:Bouton pour mettre le locator ZPP au milieu du ZPP 
# 0n:Bouton pour snaper le locator a un objet
# 0o:Fonction de calcul de la bounding box de la scene
# 0p:Bouton pour cocher/decocher l'overscan de la cam ref
# 0p:Control de renderUsingFilmTranslate
# 0q:rectification de centerLocatorFn,pour que ca ne fasse pas bouger le  ZPP
# 0q:Bouton pour cocher/decocher l'overscan joue sur l'overscan de la centerCam
# 0r:Changement du nom de la fonction get_locator vers get_ZPP_locator
# 0s:Connexion des valeurs de monitoring NOP et FOP sur CenterCamShape
# 0s:Maj de la fonction autoFarObjectsDistance pour exclure les locators
# 0t:Maj des controls pour les modes cameras et le decalage des lointains
# 0t:Changement de la fonction updateCameraFn() pour ne pas detuire la fenetre
# 0t:Ajout de l'attribut DecalageDesProches (efface precedemment par erreur)
# 1a:Passage en mode "Belle interface qui dechire sa race"
# 1b:Ajout du mode Easy, lorsqu'on passe en mode easy, la camera selectionne passe en mode "Do Not use locator", et les locators sont caches
# 1b:Mise a jour de la fonction autoFarObjectsDistanceFn pour prendre une valeur minimale si la scene est vide
# 1b:Ajout des menus "window" et "Mode"
# 1c:utilise le plug version 1a
# 1c:attrcontrolGroup de monitoring connectes sur 3DSR1.output23 et 3DSR1.output24
# 1d:dans le mode easy, rajout de la partie Stereo Management avec le decalage des lointains
# 1d:AutoFarFn prend en compte dans la bounding box la camera selectionnee 
# 1e: utilise le plugin compile en C++
# 1f: utilise le creator compile avec le plugin


# ToDo:



#
# AUTEUR : FM pour SupamonkS
#

import sys,math
import maya.cmds as cmds
#import Create_Delete_3DSR1rig_v5f as create


#-----------------------------------------------------------------------------------------
#___________________________ Variables Globales _________________________________________#
#_________________________________________________________________________________________

#Cameras
_selectedRefCam =""
_selected3DSR1Cam =""
_selected3DSR1CamShape =""
_selected3DSR1ZPPLocator=""
_selected3DSR1FOPLocator=""
_selected3DSR1NOPLocator=""

#Colors
_colorText=[0.781,0.781,0.781]
_colorStroke=[0.164,0.164,0.164]
_colorWindow=[0.265625,0.265625,0.265625]
_colorRed=[0.3515625,0.2265625,0.2265625]
_colorGreen=[0.24609375,0.31640625,0.24609375]
_colorBlue=[0.25390625,0.25390625,0.3046875]


#Images
import os
_dossierImages = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "01_IMAGES", "_INPUT_", "ICONS-3DSR1")) + os.sep
#_dossierImages = <see active path above; was Maya prefs icons>
_buttonTextW = 103
_button_textH = 19
_buttonArrowW = 36
_buttonArrowH = 26
_textH = 10
_margeLeft = 4
_margeRight = _margeLeft

#Controls
_radioZPP=""
_radioFOP=""
_radioNOP=""
_ExpertAnimFormL=""
_EasyAnimFormL=""
_formLStereoManagement=""
_formLZPP=""
_formLFOP=""
_formLNOP=""
_textLinkedCamera=""
_textLinkedCamera_Easy=""
_buttonAnimRender2=""
_buttonAnimRender1=""
_buttonAnimRender1_Easy=""
_scrollFieldSummary=""
_tabL=""
_menuMode=""
_menuWindow=""


#-----------------------------------------------------------------------------------------
#__________________________ Creation de l'interface _____________________________________#
#_________________________________________________________________________________________

def simple3DSR1UI():
	# Globals
	global _selectedRefCam
	global _selected3DSR1Cam
	global _radioZPP
	global _radioFOP
	global _radioNOP
	global _ExpertAnimFormL
	global _EasyAnimFormL
	global _formLStereoManagement
	global _formLZPP
	global _formLFOP
	global _formLNOP
	global _textLinkedCamera
	global _textLinkedCamera_Easy
	global _buttonAnimRender1
	global _buttonAnimRender1_Easy
	global _buttonAnimRender2
	global _scrollFieldSummary
	global _tabL
	global _menuMode
	global _menuWindow
	
	# UItemplates
	if cmds.uiTemplate( 'GUI3DSR1Template', exists=True ):
		cmds.deleteUI( 'GUI3DSR1Template', uiTemplate=True )
	cmds.uiTemplate( 'GUI3DSR1Template' )

	cmds.attrFieldSliderGrp(defineTemplate='GUI3DSR1Template', cw4=[1,50,1,1], co4=(0,0,0,0))
	
	# Window
	if cmds.window("SupamonkS_3DSR1", exists = True): # test de l'existence de la fenetre
		cmds.deleteUI("SupamonkS_3DSR1") # detruit la fenetre si elle existe
	cmds.window("SupamonkS_3DSR1",title  = "SupamonkS 3DSR1", w=320,h=500, bgc=_colorWindow, menuBar=True, retain=True)  # creation de la fenetre
		#ajout des menus
	_menuWindow = cmds.menu( label='Reduce Window', postMenuCommand='ReduceFn("reduce")' )
	_menuMode = cmds.menu( label='Mode')
	cmds.menuItem(label='Easy', radioButton=False, command='switchEasyExpertUIFn("easy")')
	cmds.menuItem(label='Advanced', radioButton=True, command='switchEasyExpertUIFn("advanced")')
	
	#------------------------------------------------------------------------------------ variables locales
	my_liste_cam_stereo = lister_cam_3DSR1()
	my_liste_cam_ref = lister_cam_ref()
	my_liste_cam_ref.append('NONE')
	
	#------------------------------------------------------------------------------------ 
	
	# tabLayout (niveau0)
	_tabL = cmds.tabLayout(innerMarginWidth=0, innerMarginHeight=0, bgc=_colorWindow, scrollable=True, childResizable=True)
	
	

	
	
	#*************************************************************************************************************
	#------------------------------------------------------------------------------------ TAB 0 Rig Management
	#*************************************************************************************************************

	# formLayout (niveau1)
	RigFormL = cmds.formLayout(numberOfDivisions=100, bgc=_colorWindow, w=300, h=900)
	
	# bouton creer rig 3DSR1
	buttonCreateRig = cmds.shelfButton (w=149, h=24, marginWidth=0,marginHeight=0, annotation = "Create a 3DSR1 Rig", image = _dossierImages+"create_3dsr1_rig.BMP", command='temp = create_3DSR1rig() ; cmds.textScrollList("Control3DSR1rigList0a", e=True, append=temp) ; cmds.textScrollList("Control3DSR1rigList0b", e=True, append=temp) ; cmds.textScrollList("Control3DSR1rigList1", e=True, append=temp); cmds.textScrollList("Control3DSR1rigList1_Easy", e=True, append=temp); cmds.textScrollList("Control3DSR1rigList2", e=True, append=temp); cmds.textScrollList("Control3DSR1rigList0b", e=True, selectItem=temp) ; selectCamStereoFn0()' )

	# separateur
	separateur1 = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')

	# textScrollList Rig 3DSR1
	cmds.textScrollList("Control3DSR1rigList0a",  numberOfRows=5, allowMultiSelection=False, append=my_liste_cam_stereo)

	# bouton supprimer rig 3DSR1
	buttonDeleteRig = cmds.shelfButton (w=149, h=24, marginWidth=0,marginHeight=0, annotation = "Delete 3DSR1 Rig", image = _dossierImages+"delete_3dsr1_rig.BMP", command='deleteRigFn(cmds.textScrollList("Control3DSR1rigList0a", q=True,  selectItem=True))' )
	
	# separateur
	separateur2 = cmds.separator (w=300, h=2, bgc=_colorStroke,style = 'in')

	# image Titre Camera Linking
	imageCameraLinking = cmds.image(w=122, h=10, image=_dossierImages+"camera_linking.BMP")

	# textScrollList Rig 3DSR1
	cmds.textScrollList('Control3DSR1rigList0b', numberOfRows=5, allowMultiSelection=False, append=my_liste_cam_stereo, selectCommand=selectCamStereoFn0)

	# textScrollList Cameras Ref
	cmds.textScrollList('ControlCamRef', numberOfRows=5, allowMultiSelection=False, append=my_liste_cam_ref, selectCommand=selectCamRefFn, en=False)

	# bouton Update
	buttonUpdateCameraList1 = cmds.shelfButton (w=149, h=24, marginWidth=0,marginHeight=0, annotation = "Update Cameras List", image = _dossierImages+"update_cam_list.BMP", command='updateCamerasFn()')
	
	# separateur
	separateur3 = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')

	# image Gros Logo
	imageGrosLogo= cmds.image(w=271, h=83, image=_dossierImages+"logo.BMP")
	
	#------------------------------------------------------------------------------------ Attachment to the formLayout
	
	cmds.formLayout(RigFormL, edit=True, attachForm=[(buttonCreateRig,"top", 18),(buttonCreateRig,"left", _margeLeft),
													 (separateur1,"top", 57),(separateur1,"left", _margeLeft),(separateur1,"right", _margeRight),
													 ("Control3DSR1rigList0a","top", 71),("Control3DSR1rigList0a","left", _margeLeft),("Control3DSR1rigList0a","right", _margeRight),
													 (buttonDeleteRig,"top", 144),(buttonDeleteRig,"left", _margeLeft),
													 (separateur2,"top", 180),(separateur2,"left", _margeLeft),(separateur2,"right", _margeRight),
													 (imageCameraLinking,"top", 190),(imageCameraLinking,"left", _margeLeft),
													 ("Control3DSR1rigList0b","top", 212),("Control3DSR1rigList0b","left", _margeLeft),("Control3DSR1rigList0b","right", _margeRight),
													 ("ControlCamRef","top", 287),("ControlCamRef","left", _margeLeft),("ControlCamRef","right", _margeRight),
													 (buttonUpdateCameraList1,"top", 365),(buttonUpdateCameraList1,"left", _margeLeft),
													 (separateur3,"top", 414),(separateur3,"left", _margeLeft),(separateur3,"right", _margeRight),
													 (imageGrosLogo,"top", 431),(imageGrosLogo,"left", 6)
													])	
	
	
	
	#*************************************************************************************************************
	#------------------------------------------------------------------------------------ TAB 1 Anim Management Expert
	#*************************************************************************************************************
	
	cmds.setParent(_tabL) #parent = _tabL
	
	# columnLayout (niveau0)
	AnimColumnL = cmds.columnLayout( adjustableColumn=True)
	
	# formLayout (niveau1)
	_ExpertAnimFormL = cmds.formLayout(numberOfDivisions=100, bgc=_colorWindow, w=300, h=900)

	#------------------------------------------------------------------------------------ Header
	# image Petit Logo
	imagePetitLogo1= cmds.image(w=92, h=29, image=_dossierImages+"logo_small.BMP")
	
	# bouton Anim/Render Mode
	_buttonAnimRender1 = cmds.shelfButton (w=103, h=24, marginWidth=0, marginHeight=0, annotation = 'Switch between Animation and Render Modes. You must use "Render Mode" when rendering parallel stereo cameras. When "Render Mode" is on, the display in the viewport is not accurate.', image = _dossierImages+"anim_mode.BMP", command=modeAnimRenderFn)

	# separateur
	separateur4 = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')
	
	#------------------------------------------------------------------------------------ Cameras
	
	# bouton Update
	buttonUpdateCameraList2 = cmds.shelfButton (w=20, h=20, marginWidth=0,marginHeight=0, annotation = "Update Cameras List", image = _dossierImages+"refresh_icon.BMP", command='updateCamerasFn()')
	
	# image Rig List
	imageRigList = cmds.image(w=46, h=9, image=_dossierImages+"txt_rig_list.BMP")
	
	# checkBox Overscan
	cmds.checkBox('ControlOverscanShow', w=13, h=13, label ="", annotation='Show Resolution Gate and Overscan ', value = True)
	
	# image Show Overscan
	imageShowOverscan = cmds.image(w=91, h=10, image=_dossierImages+"show_overscan.BMP")

	# textScrollList Rig 3DSR1
	cmds.textScrollList("Control3DSR1rigList1",  numberOfRows=5, allowMultiSelection=False, append=my_liste_cam_stereo, selectCommand=selectCamStereoFn1)
	
	# bouton Select highlighted 3DSR1 Camera
	buttonSelect3DSR1 = cmds.shelfButton (w=103, h=18, mw=0,mh=0, annotation = "Select 3DSR1 in viewport", image = _dossierImages+"select_3dsr1.BMP", command='select3DSR1CamInViewportFn()')
	
	# image Linked Camera
	imageLinkedCamera= cmds.image(w=93, h=10, image=_dossierImages+"txt_linked_camera.BMP")
	
	# textfield Linked Camera
	_textLinkedCamera = cmds.textField(h=20, editable=False, text="No 3DSR1 Rig selected", annotation="Displays the name of the Reference Camera attached to the selected 3DSR1 rig")
	
	# bouton Select highlighted Ref Camera
	buttonSelectRefCam = cmds.shelfButton (w=103, h=18, mw=0,mh=0, annotation = "Select 3DSR1 in viewport", image = _dossierImages+"select_ref_cam.BMP", command='selectRefCamInViewportFn()')
	
	# separateur
	separateur5 = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')
	
	#------------------------------------------------------------------------------------ Zero Parallax Distance
	# image Convergence Plane
	imageConvergencePlane= cmds.image(w=170, h=20, image=_dossierImages+"txt_convergence_plane_red.BMP")
	
	# Zero Parallax Distance Monitoring	
	cmds.attrFieldSliderGrp('ControlZPPDistanceMonitor', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, annotation='Convergence Plane Distance')
	
	# image Show Plane
	imageShowPlaneZPP = cmds.image(w=76, h=22, image=_dossierImages+"txt_show_plane.BMP")
	
	# columnLayout 
	ZPPShowL = cmds.columnLayout( columnAttach=('both', 0), columnWidth=155, bgc=_colorWindow )

	# attrControlGrp Show / Hide ZPP
	cmds.attrControlGrp('ControlZPPShow', label='', attribute="side.visibility", annotation='Show or Hide Convergence Plane')
	cmds.setParent('..')
	
	# frameLayoutZPP
	frameLZPP = cmds.frameLayout( label='Use Locator / Manual Value', w=286, h=145, collapsable=True, borderVisible=True, borderStyle="etchedIn", labelAlign='center', bgc=_colorWindow,  collapseCommand='resizeWindowFn("ZPP","collapse")', expandCommand='resizeWindowFn("ZPP","expand")')
	
	# formLayoutZPP
	_formLZPP = cmds.formLayout(numberOfDivisions=100, bgc=_colorRed, w=286, h=145)
	
	# image Use Locator
	imageUseLocatorZPP = cmds.image(w=69, h=10, image=_dossierImages+"use_locator_red.BMP")
	
	# image barre verticale
	imageBarreVerticaleZPP = cmds.image(w=3, h=38, image=_dossierImages+"separator_V.BMP")
	
	# radioButton Use Locator
	_radioZPP = cmds.radioButtonGrp(numberOfRadioButtons=2, labelArray2=['', ''], columnWidth2=[50,15], bgc=_colorWindow)
	
	# Popup SetKey
	cmds.popupMenu()
	cmds.menuItem (label="Set Key", command = 'cmds.setKeyframe(_selected3DSR1Cam, attribute="ZeroParalaxUseLocator")')
	cmds.menuItem (label="Delete Keys", command='cmds.cutKey (_selected3DSR1Cam, clear=True, attribute="ZeroParalaxUseLocator")')
	
	# attrControlGrp Use Locator (!!a cacher!!)
	cmds.attrControlGrp('ControlZPPUseLocator', label='Use Locator', attribute="side.visibility")
	
	# image Manual Value
	imageManualValueZPP = cmds.image(w=83, h=10, image=_dossierImages+"manual_value_red.BMP")
	
	# bouton Select Locator
	buttonSelectLocatorZPP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Select Locator in viewport", image = _dossierImages+"select_locator.BMP", command='selectLocatorInViewportFn("ZPP")' )
	
	# bouton Snap to Object 
	buttonSnapLocatorZPP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Snap locator to the selected object", image = _dossierImages+"snap_to_object.BMP", command='snapLocatorFn("ZPP")')
	
	# bouton Center Locator
	buttonCenterLocatorZPP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Make locator face camera", image = _dossierImages+"center_locator.BMP", command='centerLocatorFn("ZPP")')
	
	# image Offset ZPP
	imageOffsetZPP = cmds.image(w=48, h=13, image=_dossierImages+"txt_offset_red.BMP")
	
	# Zero Parallax Shift control
	cmds.attrFieldSliderGrp('ControlShiftZPP', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, bgc=_colorWindow)
	
	# bouton Transfert Value Right
	buttonTransfertLoc2ManualZPP = cmds.shelfButton(w=36, h=26, mw=0,mh=0, image = _dossierImages+"arrow_R.BMP", annotation='Copy Locator Distance to Manual Distance', command='CopyLocatorToManualDistanceFn("ZPP")' )
	
	# bouton Transfert Value Left
	buttonTransfertManual2LocZPP = cmds.shelfButton(w=36, h=26, mw=0,mh=0, image = _dossierImages+"arrow_L.BMP", annotation='Copy Manual Distance to Locator Distance', command='CopyManualToLocatorDistanceFn("ZPP")' )
	
	# image Transfert Value
	imageTransfertValueZPP = cmds.image(w=45, h=23, image=_dossierImages+"txt_transfert_value_red.BMP")
	
	# attrControlGrp ManualZPPDistance
	cmds.attrFieldSliderGrp('ControlZPPDistance', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, en=True, bgc=_colorWindow)

	# Attachment to the _formLZPP formLayout
	cmds.formLayout(_formLZPP, edit=True, attachForm=[	(imageUseLocatorZPP,"top", 5), (imageUseLocatorZPP,"left", 28),
														(imageManualValueZPP,"top", 5), (imageManualValueZPP,"left", 194),
														(imageBarreVerticaleZPP,"left", 148),(imageBarreVerticaleZPP,"top", 0),
														(_radioZPP,"top",4),(_radioZPP,"left",115),
														(buttonSelectLocatorZPP,"top", 27), (buttonSelectLocatorZPP,"left", 9),
														(buttonSnapLocatorZPP,"left", 9),
														(buttonCenterLocatorZPP,"left", 9),
														(imageOffsetZPP,"left", 9),
														(buttonTransfertLoc2ManualZPP,"top",38), (buttonTransfertLoc2ManualZPP,"left",132),
														(buttonTransfertManual2LocZPP,"left",132),
														(imageTransfertValueZPP,"left",128),
														('ControlZPPDistance',"left",202),('ControlZPPDistance',"top",55),
														('ControlZPPUseLocator',"top",150)
													],
										attachControl=[	(buttonSnapLocatorZPP,"top",5,buttonSelectLocatorZPP),
														(buttonCenterLocatorZPP,"top",5,buttonSnapLocatorZPP),
														(imageOffsetZPP,"top",10,buttonCenterLocatorZPP),
														('ControlShiftZPP',"left",3,imageOffsetZPP),('ControlShiftZPP',"top",7,buttonCenterLocatorZPP),
														(buttonTransfertManual2LocZPP,"top",3,buttonTransfertLoc2ManualZPP),
														(imageTransfertValueZPP,"top",3,buttonTransfertManual2LocZPP)
													]
													)
	
	cmds.setParent(_ExpertAnimFormL) 
	# separateur
	separateur6 = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')
	
	#------------------------------------------------------------------------------------ Far Objects 
	
	# image Far Objects Plane
	imageFarObjectsPlane= cmds.image(w=170, h=20, image=_dossierImages+"txt_far_plane_green.BMP")
	
	# Far Objects Distance Monitoring	
	cmds.attrFieldSliderGrp('ControlFOPDistanceMonitor', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, annotation='Far Objects Distance')	

	# image Show Far Objects Plane
	imageShowPlaneFOP = cmds.image(w=76, h=22, image=_dossierImages+"txt_show_plane.BMP")

	# columnLayout 
	FOPShowL = cmds.columnLayout( columnAttach=('both', 0), columnWidth=155, bgc=_colorWindow )
	
	# attrControlGrp Show / Hide FOP
	cmds.attrControlGrp('ControlFarObjectsShow', label='', attribute="side.visibility", annotation='Show or Hide Far Objects Plane')
	cmds.setParent('..')

	# frameLayoutFOP
	frameLFOP = cmds.frameLayout( label='Use Locator / Manual Value', w=286, h=185, collapsable=True, borderVisible=True, borderStyle="etchedIn", labelAlign='center', bgc=_colorWindow,  collapseCommand='resizeWindowFn("FOP","collapse")', expandCommand='resizeWindowFn("FOP","expand")')

	# formLayoutFOP
	_formLFOP = cmds.formLayout(numberOfDivisions=100, bgc=_colorGreen, w=286, h=185)

	# image Use Locator
	imageUseLocatorFOP = cmds.image(w=69, h=10, image=_dossierImages+"use_locator_green.BMP")
	
	# image barre verticale
	imageBarreVerticaleFOP = cmds.image(w=3, h=38, image=_dossierImages+"separator_V.BMP")
	
	# radioButton Use Locator
	_radioFOP = cmds.radioButtonGrp(numberOfRadioButtons=2, labelArray2=['', ''], columnWidth2=[50,15], bgc=_colorWindow)

	# Popup SetKey
	cmds.popupMenu()
	cmds.menuItem (label="Set Key", command = 'cmds.setKeyframe(_selected3DSR1Cam, attribute="FarObjectsUseLocator")')
	cmds.menuItem (label="Delete Keys", command='cmds.cutKey (_selected3DSR1Cam, clear=True, attribute="FarObjectsUseLocator")')
	
	# attrControlGrp Use Locator (a cacher)
	cmds.attrControlGrp('ControlFOPUseLocator', label='Use Locator', attribute="side.visibility")
	
	# image Manual Value
	imageManualValueFOP = cmds.image(w=83, h=10, image=_dossierImages+"manual_value_green.BMP")
	
	# bouton Select Locator
	buttonSelectLocatorFOP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Select locator in viewport", image = _dossierImages+"select_locator.BMP", command='selectLocatorInViewportFn("FOP")')
	
	# bouton Snap to Object 
	buttonSnapLocatorFOP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Snap locator to the selected object", image = _dossierImages+"snap_to_object.BMP", command='snapLocatorFn("FOP")')
	
	# bouton Center Locator
	buttonCenterLocatorFOP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Make locator face camera", image = _dossierImages+"center_locator.BMP", command='centerLocatorFn("FOP")')

	# image Offset FOP
	imageOffsetFOP = cmds.image(w=48, h=13, image=_dossierImages+"txt_offset_green.BMP")
	
	# FOP Shift control
	cmds.attrFieldSliderGrp('ControlShiftFOP', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, bgc=_colorWindow)
	
	# bouton Transfert Value Right
	buttonTransfertLoc2ManualFOP = cmds.shelfButton(w=36, h=26, mw=0,mh=0, image = _dossierImages+"arrow_R.BMP", annotation='Copy Locator Distance to Manual Distance', command='CopyLocatorToManualDistanceFn("FOP")' )
	
	# bouton Transfert Value Left
	buttonTransfertManual2LocFOP = cmds.shelfButton(w=36, h=26, mw=0,mh=0, image = _dossierImages+"arrow_L.BMP", annotation='Copy Manual Distance to Locator Distance', command='CopyManualToLocatorDistanceFn("FOP")' )
	
	# image Transfert Value
	imageTransfertValueFOP = cmds.image(w=45, h=23, image=_dossierImages+"txt_transfert_value_green.BMP")

	# attrControlGrp ManualFOPDistance
	cmds.attrFieldSliderGrp('ControlFarObjectsDistance', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, en=True, bgc=_colorWindow)
	
	# separateur
	separateur7 = cmds.separator (w=268, h=2, bgc=_colorStroke, style = 'in')
	
	# bouton Auto Far Distance
	buttonAutoFarDistance = cmds.shelfButton(w=117, h=23, mw=0, mh=0, image = _dossierImages+"auto_far_distance.BMP", annotation='Sets far objects distance for the scene', command='autoFarObjectsDistanceFn()' )
	
	# Attachment to the _formLFOP formLayout
	cmds.formLayout(_formLFOP, edit=True, attachForm=[	(imageUseLocatorFOP,"top", 5), (imageUseLocatorFOP,"left", 28),
														(imageManualValueFOP,"top", 5), (imageManualValueFOP,"left", 194),
														(imageBarreVerticaleFOP,"left", 148),(imageBarreVerticaleFOP,"top", 0),
														(_radioFOP,"top",4),(_radioFOP,"left",115),
														(buttonSelectLocatorFOP,"top", 27), (buttonSelectLocatorFOP,"left", 9),
														(buttonSnapLocatorFOP,"left", 9),
														(buttonCenterLocatorFOP,"left", 9),
														(imageOffsetFOP,"left", 9),
														(buttonTransfertLoc2ManualFOP,"top",38), (buttonTransfertLoc2ManualFOP,"left",132),
														(buttonTransfertManual2LocFOP,"left",132),
														(imageTransfertValueFOP,"left",128),
														('ControlFarObjectsDistance',"left",202),('ControlFarObjectsDistance',"top",55),
														(separateur7,"left",4),(separateur7,"top",130),(separateur7,"right",4),
														(buttonAutoFarDistance,"left",80),
														('ControlFOPUseLocator',"top",200)
													],
										attachControl=[	(buttonSnapLocatorFOP,"top",5,buttonSelectLocatorFOP),
														(buttonCenterLocatorFOP,"top",5,buttonSnapLocatorFOP),
														(imageOffsetFOP,"top",10,buttonCenterLocatorFOP),
														('ControlShiftFOP',"left",3,imageOffsetFOP),('ControlShiftFOP',"top",7,buttonCenterLocatorFOP),
														(buttonTransfertManual2LocFOP,"top",3,buttonTransfertLoc2ManualFOP),
														(imageTransfertValueFOP,"top",3,buttonTransfertManual2LocFOP),
														(buttonAutoFarDistance, "top", 5 ,separateur7)
													]
													)
	
	
	cmds.setParent(_ExpertAnimFormL) 
	# separateur
	separateur8 = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')

	#------------------------------------------------------------------------------------ Near Objects 
	
	# image Near Objects Plane
	imageNearObjectsPlane= cmds.image(w=170, h=20, image=_dossierImages+"txt_near_plane_blue.BMP")
	
	# Near Objects Distance Monitoring	
	cmds.attrFieldSliderGrp('ControlNOPDistanceMonitor', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, annotation='Near Objects Distance')	

	# image Show Near Objects Plane
	imageShowPlaneNOP = cmds.image(w=76, h=22, image=_dossierImages+"txt_show_plane.BMP")	

	# columnLayout 
	NOPShowL = cmds.columnLayout( columnAttach=('both', 0), columnWidth=155, bgc=_colorWindow )
	
	# attrControlGrp Show / Hide FOP
	cmds.attrControlGrp('ControlNearObjectsShow', label='', attribute="side.visibility", annotation='Show or Hide Near Objects Plane')
	cmds.setParent('..')

	# frameLayoutNOP
	frameLNOP = cmds.frameLayout( label='Use Locator / Manual Value', w=286, h=180, collapsable=True, borderVisible=True, borderStyle="etchedIn", labelAlign='center', bgc=_colorWindow, collapseCommand='resizeWindowFn("NOP","collapse")', expandCommand='resizeWindowFn("NOP","expand")')

	# formLayoutNOP
	_formLNOP = cmds.formLayout(numberOfDivisions=100, bgc=_colorBlue, w=286, h=180)

	# image Use Locator
	imageUseLocatorNOP = cmds.image(w=69, h=10, image=_dossierImages+"use_locator_blue.BMP")
	
	# image barre verticale
	imageBarreVerticaleNOP = cmds.image(w=3, h=38, image=_dossierImages+"separator_V.BMP")
	
	# radioButton Use Locator
	_radioNOP = cmds.radioButtonGrp(numberOfRadioButtons=2, labelArray2=['', ''], columnWidth2=[50,15], bgc=_colorWindow)

	# Popup SetKey
	cmds.popupMenu()
	cmds.menuItem (label="Set Key", command = 'cmds.setKeyframe(_selected3DSR1Cam, attribute="NearObjectsUseLocator")')
	cmds.menuItem (label="Delete Keys", command='cmds.cutKey (_selected3DSR1Cam, clear=True, attribute="NearObjectsUseLocator")')
	
	# attrControlGrp Use Locator (a cacher)
	cmds.attrControlGrp('ControlNOPUseLocator', label='Use Locator', attribute="side.visibility")

	# image Manual Value
	imageManualValueNOP = cmds.image(w=83, h=10, image=_dossierImages+"manual_value_blue.BMP")
	
	# bouton Select Locator
	buttonSelectLocatorNOP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Select locator in viewport", image = _dossierImages+"select_locator.BMP", command='selectLocatorInViewportFn("NOP")')
	
	# bouton Snap to Object 
	buttonSnapLocatorNOP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Snap locator to the selected object", image = _dossierImages+"snap_to_object.BMP", command='snapLocatorFn("NOP")')
	
	# bouton Center Locator
	buttonCenterLocatorNOP = cmds.shelfButton (w=103, h=19, mw=0,mh=0, annotation = "Make locator face camera", image = _dossierImages+"center_locator.BMP", command='centerLocatorFn("NOP")')

	# image Offset NOP
	imageOffsetNOP = cmds.image(w=48, h=13, image=_dossierImages+"txt_offset_blue.BMP")
	
	# NOP Shift control
	cmds.attrFieldSliderGrp('ControlShiftNOP', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, bgc=_colorWindow)

	# bouton Transfert Value Right
	buttonTransfertLoc2ManualNOP = cmds.shelfButton(w=36, h=26, mw=0,mh=0, image = _dossierImages+"arrow_R.BMP", annotation='Copy Locator Distance to Manual Distance', command='CopyLocatorToManualDistanceFn("NOP")' )
	
	# bouton Transfert Value Left
	buttonTransfertManual2LocNOP = cmds.shelfButton(w=36, h=26, mw=0,mh=0, image = _dossierImages+"arrow_L.BMP", annotation='Copy Manual Distance to Locator Distance', command='CopyManualToLocatorDistanceFn("NOP")' )
	
	# image Transfert Value
	imageTransfertValueNOP = cmds.image(w=45, h=23, image=_dossierImages+"txt_transfert_value_blue.BMP")

	# attrFieldSliderGrp ManualNOPDistance
	cmds.attrFieldSliderGrp('ControlNearObjectsDistance', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, en=True, bgc=_colorWindow)

	# separateur
	separateur8b = cmds.separator (w=268, h=2, bgc=_colorStroke, style = 'in')
	
	# image Use Safe Zone
	imageUseSafeZone = cmds.image(w=143, h=16, image=_dossierImages+"txt_use_safe_zone_blue.BMP")
	
	# UseSafeZone columnLayout 
	UseSafeZoneL = cmds.columnLayout( columnAttach=('both', 0), columnWidth=155, bgc=_colorWindow )
	
	# attrControlGrp Use Safe Zone
	cmds.attrControlGrp('ControlUseSafeZone', label='', attribute="side.visibility", annotation='Show or Hide Near Objects Plane')
	cmds.setParent('..')
	
	# image Near Objects Offset
	imageNearObjectsOffset = cmds.image(w=110, h=17, image=_dossierImages+"txt_near_objects_offset_blue.BMP")

	# attrFieldSliderGrp ControlNearObjectsOffset
	cmds.attrFieldSliderGrp('ControlNearObjectsOffset', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, en=True, bgc=_colorWindow)

	# Attachment to the _formLNOP formLayout
	cmds.formLayout(_formLNOP, edit=True, attachForm=[	(imageUseLocatorNOP,"top", 5), (imageUseLocatorNOP,"left", 28),
														(imageManualValueNOP,"top", 5), (imageManualValueNOP,"left", 194),
														(imageBarreVerticaleNOP,"left", 148),(imageBarreVerticaleNOP,"top", 0),
														(_radioNOP,"top",4),(_radioNOP,"left",115),
														(buttonSelectLocatorNOP,"top", 27), (buttonSelectLocatorNOP,"left", 9),
														(buttonSnapLocatorNOP,"left", 9),
														(buttonCenterLocatorNOP,"left", 9),
														(imageOffsetNOP,"left", 9),
														(buttonTransfertLoc2ManualNOP,"top",38), (buttonTransfertLoc2ManualNOP,"left",132),
														(buttonTransfertManual2LocNOP,"left",132),
														(imageTransfertValueNOP,"left",128),
														('ControlNearObjectsDistance',"left",202),('ControlNearObjectsDistance',"top",55),
														(separateur8b,"left",4),(separateur8b,"top",130),(separateur8b,"right",4),
														(imageUseSafeZone,"left", -50),
														('ControlNOPUseLocator',"top",200)
													],
										attachControl=[	(buttonSnapLocatorNOP,"top",5,buttonSelectLocatorNOP),
														(buttonCenterLocatorNOP,"top",5,buttonSnapLocatorNOP),
														(imageOffsetNOP,"top",10,buttonCenterLocatorNOP),
														('ControlShiftNOP',"left",3,imageOffsetNOP),('ControlShiftNOP',"top",7,buttonCenterLocatorNOP),
														(buttonTransfertManual2LocNOP,"top",3,buttonTransfertLoc2ManualNOP),
														(imageTransfertValueNOP,"top",3,buttonTransfertManual2LocNOP),
														(imageUseSafeZone,"top", 6, separateur8b),
														(UseSafeZoneL,"left", -140, imageUseSafeZone),(UseSafeZoneL,"top", 6, separateur8b),
														(imageNearObjectsOffset,"left",3,UseSafeZoneL),(imageNearObjectsOffset,"top", 6, separateur8b),
														('ControlNearObjectsOffset',"left",3,imageNearObjectsOffset),('ControlNearObjectsOffset',"top", 4, separateur8b)
													]
													)	
	
	cmds.setParent(_ExpertAnimFormL) 
	# separateur
	separateur9 = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')


	#------------------------------------------------------------------------------------ Stereo Management
	
	# image Stereo Management
	imageStereoManagement = cmds.image(w=140, h=10, image=_dossierImages+"txt_stereo_management.BMP")
	
	# frameLayout Stereo Management
	frameLStereoManagement = cmds.frameLayout( label='Options', w=286, h=147, collapsable=True, borderVisible=True, borderStyle="etchedIn", labelAlign='center', bgc=_colorWindow, collapseCommand='resizeWindowFn("StereoManagement","collapse")', expandCommand='resizeWindowFn("StereoManagement","expand")')

	# formLayout Stereo Management
	_formLStereoManagement = cmds.formLayout(numberOfDivisions=100, bgc=_colorWindow, w=286, h=147)
	
	# image Screen Size
	imageScreenSize = cmds.image(w=65, h=10, image=_dossierImages+"txt_screen_size.BMP")
	
	# image Stereo Mode
	imageStereoMode = cmds.image(w=76, h=10, image=_dossierImages+"txt_stereo_mode.BMP")	
	
	# image Camera Mode
	imageCameraMode = cmds.image(w=88, h=10, image=_dossierImages+"txt_camera_mode.BMP")	
	
	# image Constraint Angle
	imageConstraintAngle = cmds.image(w=98, h=13, image=_dossierImages+"constraint_angle.BMP")
	
	# optionMenu Rig 3DSR1
	cmds.optionMenu ('ControlScreenSize', changeCommand=screenSizeFn)
	cmds.menuItem (label="Computer Screen")
	cmds.menuItem (label="HD TV")
	cmds.menuItem (label="Classic Cinema")
	cmds.menuItem (label="King Size Cinema")
	cmds.menuItem (label="i-Max")
	cmds.menuItem (label="Custom")
	
	# image Decalage Lointains
	imageDecalageLointains = cmds.image(w=55, h=13, image=_dossierImages+"txt_offset_02.BMP")
	
	# attrFieldSliderGrp Decalage des lointains
	cmds.attrFieldSliderGrp('ControlDecalageLointains', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, en=True, bgc=_colorWindow)
	
	# attrFieldSliderGrp Angle de contrainte
	cmds.attrFieldSliderGrp('ControlAngleContrainte',w=54, useTemplate='GUI3DSR1Template', fmn=-180, fmx=180, label = '', precision=2, fieldStep=0.1)
	
	# Attachment to the _formLNOP formLayout
	cmds.formLayout(_formLStereoManagement, edit=True, attachForm=[	(imageScreenSize,"left", 17),(imageScreenSize,"top", 21),
																	(imageStereoMode,"left", 13),
																	(imageCameraMode,"left", 10),
																	(imageConstraintAngle,"left", 47),
																	('ControlScreenSize',"left",102),('ControlScreenSize',"top",15),
																	(imageDecalageLointains,"left",221),(imageDecalageLointains,"top",0),
																	('ControlDecalageLointains',"top",16),
																	('ControlAngleContrainte',"left",156)
																	
													],
										attachControl=[	(imageStereoMode,"top", 20, imageScreenSize),
														(imageCameraMode,"top", 20, imageStereoMode),
														(imageConstraintAngle,"top", 20,imageCameraMode),
														('ControlDecalageLointains',"left",7,'ControlScreenSize'),
														('ControlAngleContrainte',"top", 19,imageCameraMode)
													]
													)
	
	
	#------------------------------------------------------------------------------------ Attachment to the _ExpertAnimFormL formLayout
	
	# Cameras
	cmds.formLayout(_ExpertAnimFormL, edit=True, attachForm=[(imagePetitLogo1,"top", 7),(imagePetitLogo1,"left", _margeLeft),
													 (_buttonAnimRender1,"top", 11),(_buttonAnimRender1,"left", 174),
													 (separateur4,"top", 40),(separateur4,"left", _margeLeft),(separateur4,"right", _margeRight),
													 (buttonUpdateCameraList2,"top",46),(buttonUpdateCameraList2,"left", _margeLeft),
													 (imageRigList,"top",52),
													 ('ControlOverscanShow',"top",50),('ControlOverscanShow',"left",164),
													 (imageShowOverscan,"top",52),
													 ("Control3DSR1rigList1","left", _margeLeft),("Control3DSR1rigList1","right", _margeRight),
													 (buttonSelect3DSR1,"left", 98),
													 (imageLinkedCamera,"left", _margeLeft),
													 (_textLinkedCamera,"left", _margeLeft),(_textLinkedCamera,"right", _margeRight),
													 (buttonSelectRefCam,"left", 98),
													 (separateur5,"top", 229),(separateur5,"left", _margeLeft),(separateur5,"right", _margeRight)
													 ],
										attachControl=[	(imageRigList,"left",5,buttonUpdateCameraList2),
														(imageShowOverscan,"left",5,'ControlOverscanShow'),
														("Control3DSR1rigList1","top",4,buttonUpdateCameraList2),
														(buttonSelect3DSR1,"top", 4, "Control3DSR1rigList1"),
														(imageLinkedCamera,"top", 4, buttonSelect3DSR1),
														(_textLinkedCamera,"top", 4, imageLinkedCamera),
														(buttonSelectRefCam,"top", 4, _textLinkedCamera)
													])
	# ZPP
	cmds.formLayout(_ExpertAnimFormL, edit=True, attachForm=[	(imageConvergencePlane,"left", _margeLeft),
														("ControlZPPDistanceMonitor","left",208),
														(imageShowPlaneZPP,"left",0),
														(ZPPShowL,"left",-65),
														(frameLZPP,"left",_margeLeft),
														(separateur6,"left", _margeLeft),(separateur6,"right", _margeRight)
													 ],
										attachControl=[	(imageConvergencePlane,"top", 4, separateur5),
														("ControlZPPDistanceMonitor","top", 4, separateur5),
														(imageShowPlaneZPP,"top", 1, imageConvergencePlane),
														(ZPPShowL,"top", 3, imageConvergencePlane),
														(frameLZPP,"top", 6, ZPPShowL),
														(separateur6,"top", 8,frameLZPP)
														])
														
	# FOP
	cmds.formLayout(_ExpertAnimFormL, edit=True, attachForm=[	(imageFarObjectsPlane,"left", _margeLeft),
														("ControlFOPDistanceMonitor","left",208),
														(imageShowPlaneFOP,"left",0),
														(FOPShowL,"left",-65),
														(frameLFOP,"left",_margeLeft),
														(separateur8,"left", _margeLeft),(separateur8,"right", _margeRight)
													],
										attachControl=[	(imageFarObjectsPlane,"top", 4, separateur6),
														("ControlFOPDistanceMonitor","top", 4, separateur6),
														(imageShowPlaneFOP,"top", 1, imageFarObjectsPlane),
														(FOPShowL,"top", 3, imageFarObjectsPlane),
														(frameLFOP,"top", 6, FOPShowL),
														(separateur8,"top", 8,frameLFOP)
														])
	
	# NOP
	cmds.formLayout(_ExpertAnimFormL, edit=True, attachForm=[	(imageNearObjectsPlane,"left", _margeLeft),
														("ControlNOPDistanceMonitor","left",208),
														(imageShowPlaneNOP,"left",0),
														(NOPShowL,"left",-65),
														(frameLNOP,"left",_margeLeft),
														(separateur9,"left", _margeLeft),(separateur9,"right", _margeRight)
													],
										attachControl=[	(imageNearObjectsPlane,"top", 4, separateur8),
														("ControlNOPDistanceMonitor","top", 4, separateur8),
														(imageShowPlaneNOP,"top", 1, imageNearObjectsPlane),
														(NOPShowL,"top", 3, imageNearObjectsPlane),
														(frameLNOP,"top", 6, NOPShowL),
														(separateur9,"top", 8,frameLNOP)
														])

	# Stereo Management
	cmds.formLayout(_ExpertAnimFormL, edit=True, attachForm=[	(imageStereoManagement,"left", _margeLeft),
														(frameLStereoManagement,"left",_margeLeft)
													],
										attachControl=[	(imageStereoManagement,"top", 8, separateur9),
														(frameLStereoManagement,"top", 10, imageStereoManagement)
														])

	#*************************************************************************************************************
	#------------------------------------------------------------------------------------ TAB 1 Anim Management Easy
	#*************************************************************************************************************
	
	cmds.setParent(AnimColumnL) #parent = AnimColumnL
	
	# formLayout (niveau1)
	_EasyAnimFormL = cmds.formLayout(numberOfDivisions=100, bgc=_colorWindow, w=300, h=900, vis=0)

	#------------------------------------------------------------------------------------ Header
	# image Petit Logo
	imagePetitLogo1_Easy= cmds.image(w=92, h=29, image=_dossierImages+"logo_small.BMP")
	
	# bouton Anim/Render Mode
	_buttonAnimRender1_Easy = cmds.shelfButton (w=103, h=24, marginWidth=0, marginHeight=0, annotation = 'Switch between Animation and Render Modes. You must use "Render Mode" when rendering parallel stereo cameras. When "Render Mode" is on, the display in the viewport is not accurate.', image = _dossierImages+"anim_mode.BMP", command=modeAnimRenderFn)

	# separateur
	separateur4_Easy = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')
	
	#------------------------------------------------------------------------------------ Cameras
	
	# bouton Update
	buttonUpdateCameraList2_Easy = cmds.shelfButton (w=20, h=20, marginWidth=0,marginHeight=0, annotation = "Update Cameras List", image = _dossierImages+"refresh_icon.BMP", command='ui()')
	
	# image Rig List
	imageRigList_Easy = cmds.image(w=46, h=9, image=_dossierImages+"txt_rig_list.BMP")
	
	# checkBox Overscan
	cmds.checkBox('ControlOverscanShow_Easy', w=13, h=13, label ="", annotation='Show Resolution Gate and Overscan ', value = True)
	
	# image Show Overscan
	imageShowOverscan_Easy = cmds.image(w=91, h=10, image=_dossierImages+"show_overscan.BMP")

	# textScrollList Rig 3DSR1
	cmds.textScrollList("Control3DSR1rigList1_Easy",  numberOfRows=5, allowMultiSelection=False, append=my_liste_cam_stereo, selectCommand=selectCamStereoFn1_Easy)
	
	# bouton Select highlighted 3DSR1 Camera
	buttonSelect3DSR1_Easy = cmds.shelfButton (w=103, h=18, mw=0,mh=0, annotation = "Select 3DSR1 in viewport", image = _dossierImages+"select_3dsr1.BMP", command='select3DSR1CamInViewportFn()')
	
	# image Linked Camera
	imageLinkedCamera_Easy= cmds.image(w=93, h=10, image=_dossierImages+"txt_linked_camera.BMP")
	
	# textfield Linked Camera
	_textLinkedCamera_Easy = cmds.textField(h=20, editable=False, text="No 3DSR1 Rig selected", annotation="Displays the name of the Reference Camera attached to the selected 3DSR1 rig")
	
	# bouton Select highlighted Ref Camera
	buttonSelectRefCam_Easy = cmds.shelfButton (w=103, h=18, mw=0,mh=0, annotation = "Select 3DSR1 in viewport", image = _dossierImages+"select_ref_cam.BMP", command='selectRefCamInViewportFn()')
	
	# separateur
	separateur5_Easy = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')

	#------------------------------------------------------------------------------------ Zero Parallax Distance
	# image Convergence Plane
	imageConvergencePlane_Easy= cmds.image(w=170, h=20, image=_dossierImages+"txt_convergence_plane_red.BMP")
	
	# image Show Plane
	imageShowPlaneZPP_Easy = cmds.image(w=76, h=22, image=_dossierImages+"txt_show_plane.BMP")

	# columnLayout 
	ZPPShowL_Easy = cmds.columnLayout( columnAttach=('both', 0), columnWidth=155, bgc=_colorWindow )

	# attrControlGrp Show / Hide ZPP
	cmds.attrControlGrp('ControlZPPShow_Easy', label='', attribute="side.visibility", annotation='Show or Hide Convergence Plane')
	cmds.setParent('..')

	# image Value
	imageManualValueZPP_Easy = cmds.image(w=37, h=10, image=_dossierImages+"value.BMP")
	
	# attrControlGrp ManualZPPDistance
	cmds.attrFieldSliderGrp('ControlZPPDistance_Easy', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, en=True, bgc=_colorWindow)

	# separateur
	separateur6_Easy = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')
	
	#------------------------------------------------------------------------------------ Far Objects 
	
	# image Far Objects Plane
	imageFarObjectsPlane_Easy= cmds.image(w=170, h=20, image=_dossierImages+"txt_far_plane_green.BMP")

	# image Show Far Objects Plane
	imageShowPlaneFOP_Easy = cmds.image(w=76, h=22, image=_dossierImages+"txt_show_plane.BMP")

	# columnLayout 
	FOPShowL_Easy = cmds.columnLayout( columnAttach=('both', 0), columnWidth=155, bgc=_colorWindow )

	# attrControlGrp Show / Hide FOP
	cmds.attrControlGrp('ControlFarObjectsShow_Easy', label='', attribute="side.visibility", annotation='Show or Hide Far Objects Plane')
	cmds.setParent('..')
	
	# bouton Auto Far Distance
	buttonAutoFarDistance_Easy = cmds.shelfButton(w=117, h=23, mw=0, mh=0, image = _dossierImages+"auto_far_distance.BMP", annotation='Sets far objects distance for the scene', command='autoFarObjectsDistanceFn()' )

	# attrControlGrp ManualFOPDistance
	cmds.attrFieldSliderGrp('ControlFarObjectsDistance_Easy', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, en=True, bgc=_colorWindow)

	# separateur
	separateur7_Easy = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')

	#------------------------------------------------------------------------------------ Stereo Management
	
	# image Stereo Management
	imageStereoManagement_Easy = cmds.image(w=140, h=10, image=_dossierImages+"txt_stereo_management.BMP")

	# image Screen Size
	imageScreenSize_Easy = cmds.image(w=65, h=10, image=_dossierImages+"txt_screen_size.BMP")

	# optionMenu Rig 3DSR1
	cmds.optionMenu ('ControlScreenSize_Easy', changeCommand=screenSizeFn)
	cmds.menuItem (label="Computer Screen")
	cmds.menuItem (label="HD TV")
	cmds.menuItem (label="Classic Cinema")
	cmds.menuItem (label="King Size Cinema")
	cmds.menuItem (label="i-Max")
	cmds.menuItem (label="Custom")
	
	# attrFieldSliderGrp Decalage des lointains
	cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', w=54, useTemplate='GUI3DSR1Template', label = '', precision=2, fieldStep=0.01, en=True, bgc=_colorWindow)
	
	# image Decalage Lointains
	imageDecalageLointains_Easy = cmds.image(w=55, h=13, image=_dossierImages+"txt_offset_02.BMP")


	
	#------------------------------------------------------------------------------------ Attachment to the _ExpertAnimFormL formLayout
	
	# Cameras
	cmds.formLayout(_EasyAnimFormL, edit=True, attachForm=[(imagePetitLogo1_Easy,"top", 7),(imagePetitLogo1_Easy,"left", _margeLeft),
													 (_buttonAnimRender1_Easy,"top", 11),(_buttonAnimRender1_Easy,"left", 174),
													 (separateur4_Easy,"top", 40),(separateur4_Easy,"left", _margeLeft),(separateur4_Easy,"right", _margeRight),
												 	 (buttonUpdateCameraList2_Easy,"top",46),(buttonUpdateCameraList2_Easy,"left", _margeLeft),
													 (imageRigList_Easy,"top",52),
													 ('ControlOverscanShow_Easy',"top",50),('ControlOverscanShow_Easy',"left",164),
													 (imageShowOverscan_Easy,"top",52),
													 ("Control3DSR1rigList1_Easy","left", _margeLeft),("Control3DSR1rigList1_Easy","right", _margeRight),
													 (buttonSelect3DSR1_Easy,"left", 98),
													 (imageLinkedCamera_Easy,"left", _margeLeft),
													 (_textLinkedCamera_Easy,"left", _margeLeft),(_textLinkedCamera_Easy,"right", _margeRight),
													 (buttonSelectRefCam_Easy,"left", 98),
													 (separateur5_Easy,"top", 229),(separateur5_Easy,"left", _margeLeft),(separateur5_Easy,"right", _margeRight),
													 (imageConvergencePlane_Easy,"left", _margeLeft),
													 (imageShowPlaneZPP_Easy,"left", _margeLeft-4),
													 (ZPPShowL_Easy,"left",-65),
													 (imageManualValueZPP_Easy,"left", 124),
													 ('ControlZPPDistance_Easy',"left", 180),
													 (separateur6_Easy,"left", _margeLeft),(separateur6_Easy,"right", _margeRight),
													 (imageFarObjectsPlane_Easy,"left", _margeLeft),
													 (imageShowPlaneFOP_Easy,"left", _margeLeft-4),
													 (FOPShowL_Easy,"left",-65),
													 (buttonAutoFarDistance_Easy,"left", 40),
													 ('ControlFarObjectsDistance_Easy',"left", 180),
													 (separateur7_Easy,"left", _margeLeft),(separateur7_Easy,"right", _margeRight),
													 (imageStereoManagement_Easy,"left", _margeLeft),
													 (imageScreenSize_Easy,"left", _margeLeft),
													 ('ControlScreenSize_Easy',"left", 80),
													 (imageDecalageLointains_Easy,"left",200)
													 
													 ],
										attachControl=[	(imageRigList_Easy,"left",5,buttonUpdateCameraList2_Easy),
														(imageShowOverscan_Easy,"left",5,'ControlOverscanShow_Easy'),
														("Control3DSR1rigList1_Easy","top",4,buttonUpdateCameraList2_Easy),
														(buttonSelect3DSR1_Easy,"top", 4, "Control3DSR1rigList1_Easy"),
														(imageLinkedCamera_Easy,"top", 4, buttonSelect3DSR1_Easy),
														(_textLinkedCamera_Easy,"top", 4, imageLinkedCamera_Easy),
														(buttonSelectRefCam_Easy,"top", 4, _textLinkedCamera_Easy),
														(imageConvergencePlane_Easy,"top", 8, separateur5_Easy),
														(imageShowPlaneZPP_Easy,"top",6, imageConvergencePlane_Easy),
														(ZPPShowL_Easy,"top",8,imageConvergencePlane_Easy),
														(imageManualValueZPP_Easy,"top", 12, ZPPShowL_Easy),
														('ControlZPPDistance_Easy',"top", 9,ZPPShowL_Easy),
														(separateur6_Easy, "top", 20, imageManualValueZPP_Easy),
														(imageFarObjectsPlane_Easy,"top", 6, separateur6_Easy),
														(imageShowPlaneFOP_Easy,"top",8, imageFarObjectsPlane_Easy),
														(FOPShowL_Easy,"top",8,imageFarObjectsPlane_Easy),
														(buttonAutoFarDistance_Easy,"top", 15, FOPShowL_Easy),
														('ControlFarObjectsDistance_Easy',"top", 15, FOPShowL_Easy),
														(separateur7_Easy, "top", 20, buttonAutoFarDistance_Easy),
														(imageStereoManagement_Easy, "top", 4, separateur7_Easy),
														(imageDecalageLointains_Easy,"top", 4,imageStereoManagement_Easy),
														(imageScreenSize_Easy,"top", 12,imageDecalageLointains_Easy),
														('ControlScreenSize_Easy',"top", 4,imageDecalageLointains_Easy),
														('ControlDecalageLointains_Easy',"left",7,'ControlScreenSize_Easy'),('ControlDecalageLointains_Easy',"top", 4,imageDecalageLointains_Easy)
													])
	
	
	
	
	#*************************************************************************************************************
	#------------------------------------------------------------------------------------ TAB 2 Render Management
	#*************************************************************************************************************
	
	cmds.setParent(_tabL) #parent = _tabL
	
	# formLayout (niveau1)
	RenderFormL = cmds.formLayout(numberOfDivisions=100, bgc=_colorWindow, w=300, h=900)
	
	#------------------------------------------------------------------------------------ Header
	# image Petit Logo
	imagePetitLogo2= cmds.image(w=92, h=29, image=_dossierImages+"logo_small.BMP")
	
	# bouton Anim/Render Mode
	_buttonAnimRender2 = cmds.shelfButton (w=103, h=24, marginWidth=0, marginHeight=0, annotation = 'Switch between Animation and Render Modes. You must use "Render Mode" when rendering parallel stereo cameras. When "Render Mode" is on, the display in the viewport is not accurate.', image = _dossierImages+"anim_mode.BMP", command=modeAnimRenderFn )

	# separateur
	separateur10 = cmds.separator (w=300, h=2, bgc=_colorStroke, style = 'in')
	
	#------------------------------------------------------------------------------------ Cameras
	# bouton Update
	buttonUpdateCameraList3 = cmds.shelfButton (w=20, h=20, marginWidth=0,marginHeight=0, annotation = "Update Cameras List", image = _dossierImages+"refresh_icon.BMP", command='updateCamerasFn()')

	# image Rig List
	imageRigList2 = cmds.image(w=46, h=9, image=_dossierImages+"txt_rig_list.BMP")

	# textScrollList Rig 3DSR1
	cmds.textScrollList("Control3DSR1rigList2",  numberOfRows=5, allowMultiSelection=False, append=my_liste_cam_stereo, selectCommand=selectCamStereoFn2)
	
	#image Summary
	imageSummary = cmds.image(w=66, h=9, image=_dossierImages+"txt_summary.BMP")
	
	#textField Summary
	_scrollFieldSummary = cmds.scrollField (h=207, w=279, editable=False, wordWrap=True)
	
	#text Info Render Mode
	textInfoRenderMode = cmds.text(w=279, align='left', bgc=_colorWindow, label='Switch between Animation and Render Modes. \nYou must use "Render Mode" when rendering parallel stereo cameras. \nWhen "Render Mode" is on, the display in the viewport is not accurate.')
	
	#------------------------------------------------------------------------------------ Attachment to the formLayout
	
	cmds.formLayout(RenderFormL, edit=True, attachForm=[(imagePetitLogo2,"top", 7),(imagePetitLogo2,"left", _margeLeft),
													 (_buttonAnimRender2,"top", 11),(_buttonAnimRender2,"left", 174),
													 (separateur10,"top", 40),(separateur10,"left", _margeLeft),(separateur10,"right", _margeRight),
													 (buttonUpdateCameraList3,"top",46),(buttonUpdateCameraList3,"left", _margeLeft),
													 (imageRigList2,"top",52),
													 ("Control3DSR1rigList2","left", _margeLeft),("Control3DSR1rigList2","right", _margeRight),
													 (imageSummary,"left",_margeLeft),
													 (_scrollFieldSummary,"left",_margeLeft),(_scrollFieldSummary,"right",_margeRight),
													 (textInfoRenderMode,"left",_margeLeft),(textInfoRenderMode,"right",_margeRight)
													 ],
										attachControl=[	(imageRigList2,"left",5,buttonUpdateCameraList3),
														("Control3DSR1rigList2","top", 4, buttonUpdateCameraList3),
														(imageSummary,"top",13,"Control3DSR1rigList2"),
														(_scrollFieldSummary,"top",8,imageSummary),
														(textInfoRenderMode,"top",8, _scrollFieldSummary)
													])
	
	
	
	
	#*************************************************************************************************************
	#------------------------------------------------------------------------------------ Tab Layout
	#*************************************************************************************************************
	cmds.tabLayout( _tabL, edit=True, tabLabel=((RigFormL, 'Rig Managment'), (AnimColumnL, 'Anim Management'), (RenderFormL, 'Render Managment')), selectTabIndex=1 )


	# selection auto du rig 3DSR1 s'il n'y en a qu'un seul dans la liste
	if len(my_liste_cam_stereo)==1: 
		cmds.textScrollList('Control3DSR1rigList0b', e=True, selectIndexedItem=1)
		selectCamStereoFn0()
	elif len(my_liste_cam_stereo)>1:
		if _selected3DSR1Cam!="":
			cmds.textScrollList('Control3DSR1rigList0b', e=True, selectItem=_selected3DSR1Cam)
			selectCamStereoFn0()
		else:
			cmds.textScrollList('Control3DSR1rigList0b', e=True, selectIndexedItem=1)
			selectCamStereoFn0()
		
	# affichage
	cmds.window("SupamonkS_3DSR1", e=True, w=320,h=900)
	cmds.showWindow()



#-----------------------------------------------------------------------------------------
#_________________ Definition du switch Easy/Expert UI et du Reduce/Expand________________#
#_________________________________________________________________________________________

def switchEasyExpertUIFn(mode):
	""" Detruit le formLayout _ExpertAnimFormL(resp. _EasyAnimFormL) et le remplace par le formLayout _EasyAnimFormL(resp. _ExpertAnimFormL) """
	if mode=="easy": #passage en mode easy
		cmds.formLayout(_ExpertAnimFormL, e=True, vis=0)
		cmds.formLayout(_EasyAnimFormL, e=True, vis=1)
		cmds.window("SupamonkS_3DSR1",e=True, h=600)	
		#cmds.menu(_menuMode, e=True, label='Switch to Advanced Mode', postMenuCommand='switchEasyExpertUIFn("expert")' )
		#on affiche le ZPP et le FOP, et on cache le NOP
		cmds.setAttr(_selected3DSR1CamShape+".zeroParallaxPlane",1)
		cmds.setAttr(_selected3DSR1CamShape+".farObjectsPlane",1)
		cmds.setAttr(_selected3DSR1CamShape+".nearObjectsPlane",0)
		#on passe en mode "Do Not Use Locator" pour ZPP et FOP
		cmds.setAttr(_selected3DSR1Cam+".ZeroParalaxUseLocator",0)
		cmds.setAttr(_selected3DSR1Cam+".FarObjectsUseLocator",0)
		#on cache les locators
		cmds.setAttr(_selected3DSR1ZPPLocator+".visibility",0)
		cmds.setAttr(_selected3DSR1FOPLocator+".visibility",0)
		cmds.setAttr(_selected3DSR1NOPLocator+".visibility",0)
		#on positionne le FOP
		autoFarObjectsDistanceFn()
		
	else : #passage en mode expert
		cmds.formLayout(_EasyAnimFormL, e=True, vis=0)
		cmds.formLayout(_ExpertAnimFormL, e=True, vis=1)
		cmds.window("SupamonkS_3DSR1",e=True, h=900)
		#cmds.menu(_menuMode, e=True, label='Switch to Easy Mode', postMenuCommand='switchEasyExpertUIFn("easy")' )
		#on affiche les locators
		cmds.setAttr(_selected3DSR1ZPPLocator+".visibility",1)
		cmds.setAttr(_selected3DSR1FOPLocator+".visibility",1)
		cmds.setAttr(_selected3DSR1NOPLocator+".visibility",1)

#-------------------------------------------------------------------------------------------------------------------------			
def	ReduceFn(action):
	if action=="reduce": #reduction
		cmds.window("SupamonkS_3DSR1",e=True, h=109)
		cmds.menu(_menuWindow, e=True, label='Expand Window', postMenuCommand='ReduceFn("expand")' )
	else: #expandition
		cmds.window("SupamonkS_3DSR1",e=True, h=900)
		cmds.menu(_menuWindow, e=True, label='Reduce Window', postMenuCommand='ReduceFn("reduce")' )
		
		
		
		
#-----------------------------------------------------------------------------------------
#__________________________ Definition des Fonctions _____________________________________#
#_________________________________________________________________________________________

def selectCamStereoFn0():
	selection = cmds.textScrollList('Control3DSR1rigList0b', q=True, selectItem=True)[0]
	cmds.textScrollList('Control3DSR1rigList1', e=True, selectItem=selection)
	cmds.textScrollList('Control3DSR1rigList1_Easy', e=True, selectItem=selection)
	selectCamStereoFn1()

#-------------------------------------------------------------------------------------------------------------------------	
def selectCamStereoFn1_Easy():
	selection = cmds.textScrollList('Control3DSR1rigList1_Easy', q=True, selectItem=True)[0]
	cmds.textScrollList('Control3DSR1rigList1', e=True, selectItem=selection) #mise a jour dans le formLayout Expert
	selectCamStereoFn1() #mise a jour des autres textScrollField dans cette fonction, via les controles du formLayout Expert

#-------------------------------------------------------------------------------------------------------------------------	
def selectCamStereoFn1():
	global _selected3DSR1Cam
	global _selected3DSR1CamShape
	global _selected3DSR1ZPPLocator
	global _selected3DSR1FOPLocator
	global _selected3DSR1NOPLocator
	global _selectedRefCam
	
	oldSelection = _selected3DSR1Cam
	newSelection = cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True)
	#print "old", oldSelection, "new", newSelection
	if newSelection != None:
		_selected3DSR1Cam = newSelection[0]
		#print "new _selected"
	#si la selection ne change pas on ne fait rien
	if _selected3DSR1Cam != oldSelection:
		#print "_selected3DSR1Cam != oldSelection"
		#si un element est selectionne
		if _selected3DSR1Cam != None: 
			#print "_selected3DSR1Cam != None"
			_selected3DSR1CamShape = get_camera_shapeNode(_selected3DSR1Cam)
			_selected3DSR1ZPPLocator = get_ZPP_locator(_selected3DSR1Cam)
			_selected3DSR1FOPLocator = get_FOP_locator(_selected3DSR1Cam)
			_selected3DSR1NOPLocator = get_NOP_locator(_selected3DSR1Cam)
			selected3DSR1Node = get_st3DSR1Node(_selected3DSR1Cam)
			#print "Stereo Camera Selected : %s" %_selected3DSR1Cam
			#print "Stereo Camera Shape Selected : %s" %_selected3DSR1CamShape
			#print "Stereo ZPP locator : %s" %_selected3DSR1ZPPLocator

			# recupere la CamRef a laquelle le 3DSR1 est associee
			associated_decomposeMatrix = cmds.listConnections (_selected3DSR1Cam+'.scale', d=0)
			if (associated_decomposeMatrix!=None):#si il y a un input
				associated_decomposeMatrix = associated_decomposeMatrix[0]
				if (cmds.nodeType(associated_decomposeMatrix)!="decomposeMatrix"): #si l'input n'est pas un node DecomposeMatrix
					#print "No associated Reference Camera."
					cmds.textScrollList('ControlCamRef', e=True, en=True, selectItem='NONE')
					_selectedRefCam='NONE'
				else: #l'input est un node DecomposeMatrix
					associated_ref_cam = cmds.listConnections (associated_decomposeMatrix+'.inputMatrix', d=0)
					if (associated_ref_cam != None):
						try :
							_selectedRefCam = associated_ref_cam[0]
							#print "Associated camera : %s" %_selectedRefCam
							cmds.textScrollList('ControlCamRef', e=True, en=True, selectItem=_selectedRefCam)				
						except :
							"Reference Camera not in list"

					else : #la camera 3DSR1 n'est associee a aucune Camera Reference
						#print "No associated Reference Camera."
						cmds.textScrollList('ControlCamRef', e=True, en=True, selectItem='NONE')
						_selectedRefCam='NONE'
			else: #s'il n'y a pas d'input
				#print "No associated Reference Camera."
				cmds.textScrollList('ControlCamRef', e=True, en=True, selectItem='NONE')
				_selectedRefCam='NONE'

			# mise a jour des textScrollList
			cmds.textScrollList('Control3DSR1rigList0b', e=True, selectItem=_selected3DSR1Cam)
			cmds.textField(_textLinkedCamera, e=True, text=_selectedRefCam)
			cmds.textField(_textLinkedCamera_Easy, e=True, text=_selectedRefCam)
			
			# mise a jour des controls de l'interface a partir des attributs de la camera 3DSR1
			cmds.checkBox('ControlOverscanShow', e=True, onCommand='overscanDisplayOnFn()',offCommand='overscanDisplayOffFn()' )
			cmds.checkBox('ControlOverscanShow_Easy', e=True, onCommand='overscanDisplayOnFn()',offCommand='overscanDisplayOffFn()' )
			
			#ZPP
			cmds.attrControlGrp('ControlZPPShow', e=True, attribute=_selected3DSR1CamShape+".zeroParallaxPlane")
			cmds.attrControlGrp('ControlZPPShow_Easy', e=True, attribute=_selected3DSR1CamShape+".zeroParallaxPlane")#ModeEasy
			cmds.attrFieldSliderGrp('ControlZPPDistanceMonitor', e=True, attribute=selected3DSR1Node+".output22")
			if cmds.control('ControlZPPUseLocator',exists=True):
				cmds.deleteUI('ControlZPPUseLocator')
				cmds.setParent(_ExpertAnimFormL)
				cmds.attrControlGrp('ControlZPPUseLocator',  attribute=_selected3DSR1Cam+".ZeroParalaxUseLocator", cc='python(\\"ZPPUseLocatorFn()\\")')
			cmds.radioButtonGrp(_radioZPP,e=True, select=2-cmds.getAttr(_selected3DSR1Cam+".ZeroParalaxUseLocator"), on1='cmds.setAttr (_selected3DSR1Cam+".ZeroParalaxUseLocator",1)', on2='cmds.setAttr (_selected3DSR1Cam+".ZeroParalaxUseLocator",0)')
			cmds.attrFieldSliderGrp('ControlZPPDistance', e=True, attribute=_selected3DSR1Cam+".ManualZeroParallaxDistanceValue")
			cmds.attrFieldSliderGrp('ControlZPPDistance_Easy', e=True, attribute=_selected3DSR1Cam+".ManualZeroParallaxDistanceValue") #ModeEasy
			cmds.attrFieldSliderGrp("ControlShiftZPP", e=True, attribute=_selected3DSR1Cam+".ShiftZPP")
			
			#FOP
			cmds.attrControlGrp('ControlFarObjectsShow', e=True, attribute=_selected3DSR1CamShape+".farObjectsPlane")
			cmds.attrControlGrp('ControlFarObjectsShow_Easy', e=True, attribute=_selected3DSR1CamShape+".farObjectsPlane")#ModeEasy
			cmds.attrFieldSliderGrp('ControlFOPDistanceMonitor', e=True, attribute=selected3DSR1Node+".output23")
			if cmds.control('ControlFOPUseLocator',exists=True):
				cmds.deleteUI('ControlFOPUseLocator')
				cmds.setParent(_ExpertAnimFormL)
				cmds.attrControlGrp('ControlFOPUseLocator',  attribute=_selected3DSR1Cam+".FarObjectsUseLocator", cc='python(\\"FOPUseLocatorFn()\\")')
			cmds.radioButtonGrp(_radioFOP,e=True, select=2-cmds.getAttr(_selected3DSR1Cam+".FarObjectsUseLocator"), on1='cmds.setAttr (_selected3DSR1Cam+".FarObjectsUseLocator",1)', on2='cmds.setAttr (_selected3DSR1Cam+".FarObjectsUseLocator",0)')
			cmds.attrFieldSliderGrp('ControlShiftFOP',  e=True, attribute=_selected3DSR1Cam+".ShiftFOP")
			cmds.attrFieldSliderGrp('ControlFarObjectsDistance', e=True, attribute=_selected3DSR1Cam+".DistanceDesLointains")
			cmds.attrFieldSliderGrp('ControlFarObjectsDistance_Easy', e=True, attribute=_selected3DSR1Cam+".DistanceDesLointains") #ModeEasy
			
			#NOP
			cmds.attrControlGrp('ControlNearObjectsShow', e=True, attribute=_selected3DSR1CamShape+".nearObjectsPlane")
			cmds.attrControlGrp('ControlUseSafeZone', e=True, attribute=_selected3DSR1Cam+".SafeZone")
			cmds.attrFieldSliderGrp('ControlNOPDistanceMonitor', e=True, attribute=selected3DSR1Node+".output24")
			if cmds.control('ControlNOPUseLocator',exists=True):
				cmds.deleteUI('ControlNOPUseLocator')
				cmds.setParent(_ExpertAnimFormL)
				cmds.attrControlGrp('ControlNOPUseLocator',  attribute=_selected3DSR1Cam+".NearObjectsUseLocator", cc='python(\\"NOPUseLocatorFn()\\")')			
			cmds.radioButtonGrp(_radioNOP,e=True, select=2-cmds.getAttr(_selected3DSR1Cam+".NearObjectsUseLocator"), on1='cmds.setAttr (_selected3DSR1Cam+".NearObjectsUseLocator",1)', on2='cmds.setAttr (_selected3DSR1Cam+".NearObjectsUseLocator",0)')
			cmds.attrFieldSliderGrp('ControlShiftNOP', e=True, attribute=_selected3DSR1Cam+".ShiftNOP")
			cmds.attrFieldSliderGrp('ControlNearObjectsDistance', e=True, attribute=_selected3DSR1Cam+".DistanceDesProches")
			cmds.attrFieldSliderGrp('ControlNearObjectsOffset', e=True, attribute=_selected3DSR1Cam+".DecalageProche")

			cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, attribute=_selected3DSR1Cam+".DecalageLointain")
			cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, attribute=_selected3DSR1Cam+".DecalageLointain")
			cmds.attrFieldSliderGrp('ControlAngleContrainte', e=True, attribute=_selected3DSR1Cam+".AngledeContrainte")

			#Render/Anim Mode
			#cmds.attrControlGrp('ControlRenderUsingFilmTranslate', e=True, attribute=_selected3DSR1Cam+".renderUsingFilmTranslate")
			if cmds.getAttr(_selected3DSR1Cam+".renderUsingFilmTranslate")==0:
				cmds.shelfButton(_buttonAnimRender1, e=True, image = _dossierImages+"anim_mode.BMP")
				cmds.shelfButton(_buttonAnimRender2, e=True, image = _dossierImages+"anim_mode.BMP")
			else:
				cmds.shelfButton(_buttonAnimRender1, e=True, image = _dossierImages+"render_mode.BMP")
				cmds.shelfButton(_buttonAnimRender2, e=True, image = _dossierImages+"render_mode.BMP")
			
			#attachement des checkbox cachees UseLocator
			cmds.formLayout(_ExpertAnimFormL, edit=True, attachForm=[('ControlZPPUseLocator',"left",-300),('ControlFOPUseLocator',"left",-300),('ControlNOPUseLocator',"left",-300)])
			#destruction et ajout des controleurs pour le stereo mode et le camera mode
			if cmds.control('ControlStereoMode', exists=True):
				cmds.deleteUI('ControlStereoMode','ControlCamerasMode')	
			cmds.setParent(_formLStereoManagement)
			cmds.attrEnumOptionMenu('ControlStereoMode', attribute=_selected3DSR1Cam+".ModeCamerasParalleles")
			cmds.attrEnumOptionMenu('ControlCamerasMode', attribute=_selected3DSR1Cam+".ModePositionCamerasContrainte")
			cmds.formLayout(_formLStereoManagement, edit=True, attachForm=[	('ControlStereoMode',"left",102),
																			('ControlCamerasMode',"left",102)],
													attachControl=[	('ControlStereoMode',"top", 4, 'ControlScreenSize'),
																	('ControlCamerasMode',"top", 4, 'ControlStereoMode')])


			# mise a jour de la Screen Size de l'interface a partir des attributs de la camera selectionnee
			# si le decalage des lointains a des keyframe
			if cmds.keyframe( _selected3DSR1Cam, attribute='DecalageLointain', query=True, keyframeCount=True )>0:
				cmds.optionMenu('ControlScreenSize', e=True, value = "Custom")
				cmds.optionMenu('ControlScreenSize_Easy', e=True, value = "Custom")
			else:# si le decalage des lointains n'a pas de keyframe
				cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, enable=False)
				cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, enable=False)
				screenSize = cmds.getAttr (_selected3DSR1Cam+".DecalageLointain")
				if screenSize == 2:
					screen = "Computer Screen"
				elif screenSize == 1.5:
					screen = "HD TV"
				elif screenSize == 1:
					screen = "Classic Cinema"
				elif screenSize == 0.5:
					screen = "King Size Cinema"
				elif screenSize == 0.2:
					screen = "i-Max"
				else :
					screen = "Custom"
					cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, enable=True)
					cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, enable=True)
				cmds.optionMenu('ControlScreenSize', e=True, value = screen)
				cmds.optionMenu('ControlScreenSize_Easy', e=True, value = screen)
			#cmds.floatField('ControlDecalageLointains', e=True, value=screenSize)

			# mise a jour du Stereo Mode de l'interface a partir des attributs de la camera selectionnee
			stereoMode = cmds.getAttr(_selected3DSR1Cam+".ModeCamerasParalleles")
			if stereoMode == 0:
				cmds.optionMenu ('ControlStereoMode', e=True, value = "Converged")
			elif stereoMode == 1:
				cmds.optionMenu ('ControlStereoMode', e=True, value = "Parallel")

			# mise a jour du Cameras Mode de l'interface a partir des attributs de la camera selectionnee
			camerasMode = cmds.getAttr (_selected3DSR1Cam+".ModePositionCamerasContrainte")
			if camerasMode == 0 :
				cmds.optionMenu ('ControlCamerasMode', e=True, value = "Free")
			if camerasMode == 1 :
				cmds.optionMenu ('ControlCamerasMode', e=True, value = "Left Constraint")
			if camerasMode == 2 :
				cmds.optionMenu ('ControlCamerasMode', e=True, value = "Right Constraint")

		#si aucun element n'est selectionne
		else: 
			cmds.textScrollList('ControlCamRef', e=True, deselectAll=True, enable=False)				
			cmds.attrFieldSliderGrp('ControlZPPDistance', e=True, enable=False)



#-------------------------------------------------------------------------------------------------------------------------	
def selectCamRefFn():
	#print "---selectCamRefFn---"
	global _selectedRefCam
	
	oldSelection = _selectedRefCam
	newSelection = cmds.textScrollList('ControlCamRef', q=True, selectItem=True)[0]
	#si la selection ne change pas on ne fait rien
	if newSelection != _selectedRefCam:
		_selectedRefCam = newSelection
		#print "Reference Camera Selected :", _selectedRefCam
		if _selectedRefCam=="NONE" :
			#on deconnecte les connexions precedentes
			#print "Deconnexion"
			disconnect_stereo_from_ref(_selected3DSR1Cam,oldSelection)
		else:
			#on fait les connexions necessaires
			if not(cmds.objExists(_selectedRefCam)):
				raise UserWarning, "Wrong camera selection, Try updatind the Camera Lists and select a coorect Reference Camera"
			if (_selectedRefCam != None):
				connect_stereo_to_ref (_selected3DSR1Cam,_selectedRefCam)
			else:
				raise UserWarning, "Bad choice, Try updating the Camera Lists and select a coorect Reference Camera"
		cmds.textField(_textLinkedCamera, e=True, text=_selectedRefCam)
		cmds.textField(_textLinkedCamera_Easy, e=True, text=_selectedRefCam)


#-------------------------------------------------------------------------------------------------------------------------	
def select3DSR1CamInViewportFn():
	#print "---select3DSR1CamInViewportFn---"
	_selected3DSR1Cam = cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True)
	if _selected3DSR1Cam != None: 
		cmds.select(_selected3DSR1Cam[0], replace=True)
	else:
		raise UserWarning, "First select a 3DSR1 Rig from list"
	
	
#-------------------------------------------------------------------------------------------------------------------------	
def selectRefCamInViewportFn():
	#print "---selectRefCamInViewportFn---"	
	_selectedRefCam = cmds.textScrollList('ControlCamRef', q=True, selectItem=True)
	if _selectedRefCam != None:
		cmds.select(_selectedRefCam[0], replace=True)
	else:
		raise UserWarning, "First select a Reference Camera from list"	
	

#-------------------------------------------------------------------------------------------------------------------------	
def selectLocatorInViewportFn(loc):
	""" selectionne dans maya le locator <loc> correspondant au rig 3DSR1 selectionne dans la GUI """ 
	#print "---selectLocatorInViewportFn---"	
	_selected3DSR1Cam = cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True)
	if _selected3DSR1Cam != None:
		if loc=="ZPP":
			cmds.select(_selected3DSR1ZPPLocator, replace=True)
		elif loc=="FOP":
			cmds.select(_selected3DSR1FOPLocator, replace=True)
		elif loc=="NOP":
			cmds.select(_selected3DSR1NOPLocator, replace=True)
	else:
		raise UserWarning, "First select a 3DSR1 Rig from list"
	
	
#-------------------------------------------------------------------------------------------------------------------------	
def updateCamerasFn ():
	#print "updateCamerasFn"
	#update cameras 3DSR1
	if cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True) != None:
		_selected3DSR1Cam = cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True)[0] #on get la selection avant update
	cmds.textScrollList('Control3DSR1rigList0a', e=True, removeAll=True)
	cmds.textScrollList('Control3DSR1rigList0b', e=True, removeAll=True)
	cmds.textScrollList('Control3DSR1rigList1', e=True, removeAll=True)
	cmds.textScrollList('Control3DSR1rigList1_Easy', e=True, removeAll=True)
	cmds.textScrollList('Control3DSR1rigList2', e=True, removeAll=True)
	my_liste_cam_stereo = lister_cam_3DSR1()
	cmds.textScrollList('Control3DSR1rigList0a', e=True, append=my_liste_cam_stereo)
	cmds.textScrollList('Control3DSR1rigList0b', e=True, append=my_liste_cam_stereo)
	cmds.textScrollList('Control3DSR1rigList1', e=True, append=my_liste_cam_stereo)
	cmds.textScrollList('Control3DSR1rigList1_Easy', e=True, append=my_liste_cam_stereo)
	cmds.textScrollList('Control3DSR1rigList2', e=True, append=my_liste_cam_stereo)
	if '_selected3DSR1Cam' in locals():
		for control in ['Control3DSR1rigList0b','Control3DSR1rigList1','Control3DSR1rigList1_Easy','Control3DSR1rigList2']:
			cmds.textScrollList(control, e=True, selectItem=_selected3DSR1Cam)
		selectCamStereoFn1()
	else:
		if cmds.textScrollList('Control3DSR1rigList1', q=True, ai=True) != None: #si la liste n'est pas vide
			for control in ['Control3DSR1rigList0b','Control3DSR1rigList1','Control3DSR1rigList1_Easy','Control3DSR1rigList2']:
				cmds.textScrollList(control, e=True, selectIndexedItem=1)
			selectCamStereoFn1()	#on appelle la fonction de selection pour relier les controls a la camera selectionnee

	#update cameras Ref	
	if cmds.textScrollList('ControlCamRef', q=True, selectItem=True) != None:
		_selectedRefCam = cmds.textScrollList('ControlCamRef', q=True, selectItem=True)[0] #on get la selection avant update
	cmds.textScrollList('ControlCamRef', e=True, removeAll=True)
	my_liste_cam_ref = lister_cam_ref()
	my_liste_cam_ref.append('NONE')
	cmds.textScrollList('ControlCamRef', e=True, append=my_liste_cam_ref)
	if '_selectedRefCam' in locals():
		cmds.textScrollList('ControlCamRef', e=True, selectItem=_selectedRefCam) #on retabLit la selection apres update


#-------------------------------------------------------------------------------------------------------------------------
def overscanDisplayOnFn():
	#print "---overscanDisplayOnFn---"	
	if (_selected3DSR1Cam==(None or "")):#pas de camera 3DSR1 selectionnee
		raise UserWarning, "No 3DSR1 selected from list"
	else : 
		cmds.setAttr (_selected3DSR1CamShape+".displayResolution",1)
		cmds.setAttr (_selected3DSR1CamShape+".overscan",1.3)


#-------------------------------------------------------------------------------------------------------------------------
def overscanDisplayOffFn():
	#print "---overscanDisplayOffFn---"	
	if (_selected3DSR1Cam==(None or "")):#pas de camera 3DSR1 selectionnee
		raise UserWarning, "No 3DSR1 selected from list"	
	else:
		cmds.setAttr (_selected3DSR1CamShape+".displayResolution",0)
		cmds.setAttr (_selected3DSR1CamShape+".overscan",1.0)


#-------------------------------------------------------------------------------------------------------------------------
def modeAnimRenderFn():
	#print "---modeAnimRenderFn---"	
	my_liste_cam_stereo = lister_cam_3DSR1()
	if my_liste_cam_stereo != []:
		oldValue=cmds.getAttr(my_liste_cam_stereo[0]+".renderUsingFilmTranslate")
		for cam in my_liste_cam_stereo :
			if oldValue==1 : #on passe en Anim Mode
				cmds.setAttr(cam+".renderUsingFilmTranslate",0)
				cmds.shelfButton(_buttonAnimRender1, e=True, image = _dossierImages+"anim_mode.BMP")
				cmds.shelfButton(_buttonAnimRender1_Easy, e=True, image = _dossierImages+"anim_mode.BMP")
				cmds.shelfButton(_buttonAnimRender2, e=True, image = _dossierImages+"anim_mode.BMP")
			else : #on passe en Render Mode
				cmds.setAttr(cam+".renderUsingFilmTranslate",1)
				cmds.shelfButton(_buttonAnimRender1, e=True, image = _dossierImages+"render_mode.BMP")
				cmds.shelfButton(_buttonAnimRender1_Easy, e=True, image = _dossierImages+"render_mode.BMP")
				cmds.shelfButton(_buttonAnimRender2, e=True, image = _dossierImages+"render_mode.BMP")
		
#-------------------------------------------------------------------------------------------------------------------------	
def ZPPUseLocatorFn():
	#print "---ZPPUseLocatorFn---"
	value = cmds.getAttr (_selected3DSR1Cam+".ZeroParalaxUseLocator")
	if value==0:
		cmds.radioButtonGrp (_radioZPP, e=True, on2='print "ZPP"')
		cmds.radioButtonGrp (_radioZPP, e=True, sl=2)
		cmds.radioButtonGrp (_radioZPP, e=True, on2='cmds.setAttr(_selected3DSR1Cam+".ZeroParalaxUseLocator", 0);print "ZPP"')
	else:
		cmds.radioButtonGrp (_radioZPP, e=True, on1='print "ZPP"')
		cmds.radioButtonGrp (_radioZPP, e=True, sl=1)
		cmds.radioButtonGrp (_radioZPP, e=True, on1='cmds.setAttr(_selected3DSR1Cam+".ZeroParalaxUseLocator", 1);print "ZPP"')

#-------------------------------------------------------------------------------------------------------------------------	
def FOPUseLocatorFn():
	#print "---FOPUseLocatorFn---"
	value = cmds.getAttr (_selected3DSR1Cam+".FarObjectsUseLocator")
	if value==0:
		cmds.radioButtonGrp (_radioFOP, e=True, on2='print "FOP"')
		cmds.radioButtonGrp (_radioFOP, e=True, sl=2)
		cmds.radioButtonGrp (_radioFOP, e=True, on2='cmds.setAttr(_selected3DSR1Cam+".FarObjectsUseLocator", 0);print "FOP"')
	else:
		cmds.radioButtonGrp (_radioFOP, e=True, on1='print "FOP"')
		cmds.radioButtonGrp (_radioFOP, e=True, sl=1)
		cmds.radioButtonGrp (_radioFOP, e=True, on1='cmds.setAttr(_selected3DSR1Cam+".FarObjectsUseLocator", 1);print "FOP"')
		
#-------------------------------------------------------------------------------------------------------------------------	
def NOPUseLocatorFn():
	#print "---NOPUseLocatorFn---"
	value = cmds.getAttr (_selected3DSR1Cam+".NearObjectsUseLocator")
	if value==0:
		cmds.radioButtonGrp (_radioNOP, e=True, on2='print "NOP"')
		cmds.radioButtonGrp (_radioNOP, e=True, sl=2)
		cmds.radioButtonGrp (_radioNOP, e=True, on2='cmds.setAttr(_selected3DSR1Cam+".NearObjectsUseLocator", 0);print "NOP"')
	else:
		cmds.radioButtonGrp (_radioNOP, e=True, on1='print "NOP"')
		cmds.radioButtonGrp (_radioNOP, e=True, sl=1)
		cmds.radioButtonGrp (_radioNOP, e=True, on1='cmds.setAttr(_selected3DSR1Cam+".NearObjectsUseLocator", 1);print "NOP"')

#-------------------------------------------------------------------------------------------------------------------------	
def centerLocatorFn(loc):
	"""permet de placer le locator <loc> face a la camera"""
	#print "---centerLocatorFn---"
	_selected3DSR1Cam = cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True)[0]
	if _selected3DSR1Cam != None:
		if loc=="ZPP":
			selectedLocator = _selected3DSR1ZPPLocator
		elif loc=="FOP":
			selectedLocator = _selected3DSR1FOPLocator
		elif loc=="NOP":
			selectedLocator = _selected3DSR1NOPLocator
			
		locatorPos= cmds.getAttr(selectedLocator+".translate")[0] #tuple
		CamPos= cmds.getAttr(_selected3DSR1Cam+".translate")[0] #tuple
		CamRot= cmds.getAttr(_selected3DSR1Cam+".rotate")[0] #tuple
		CamVectX = rotation([0,0,-1],"X", CamRot[0])
		CamVectY = rotation(CamVectX,"Y", CamRot[1])
		CamVectZ = rotation(CamVectY,"Z", CamRot[2])	
		CamVect = normerVecteur(CamVectZ)
		projectionLocator = dotProduct(CamVect , subVecteur(locatorPos , CamPos) )
		newLocatorPos = addVecteur(CamPos, multVecteur(CamVect, projectionLocator))
		cmds.setAttr (selectedLocator+".translate", newLocatorPos[0],newLocatorPos[1],newLocatorPos[2] )			
	else:
		raise UserWarning, "First select a 3DSR1 Rig from list"
		
#-------------------------------------------------------------------------------------------------------------------------	
def snapLocatorFn(loc):
	""" permet de snaper le locator <loc> sur l'objet selectionne """
	_selected3DSR1Cam = cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True)[0]
	if _selected3DSR1Cam != None:
		if loc=="ZPP":
			selectedLocator = _selected3DSR1ZPPLocator
		elif loc=="FOP":
			selectedLocator = _selected3DSR1FOPLocator
		elif loc=="NOP":
			selectedLocator = _selected3DSR1NOPLocator
	
		currentSelection = cmds.ls(selection=True, long=True)
		if (currentSelection ==[]):
			raise UserWarning, "Please first select an object to snap the Locator to"
		else :
			cmds.select(currentSelection [0])
			cmds.select (selectedLocator,  addFirst=True)
			cmds.align(x='mid',y='mid',z='mid', alignToLead=True)	
	else:
		raise UserWarning, "First select a 3DSR1 Rig from list"

#-------------------------------------------------------------------------------------------------------------------------	
def CopyLocatorToManualDistanceFn(loc):
	""" Copie la distance du locator + le shift dans ManualZeroParallaxDistanceValue """
	#print "---CopyLocatorToManualDistanceFn---"
	_selected3DSR1Cam = cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True)[0]
	if _selected3DSR1Cam != None: 
		if loc=="ZPP":
			selectedLocator = _selected3DSR1ZPPLocator
			manualDistanceAttr = ".ManualZeroParallaxDistanceValue"
			shiftAttr = ".ShiftZPP"
		elif loc=="FOP":
			selectedLocator = _selected3DSR1FOPLocator
			manualDistanceAttr = ".DistanceDesLointains"
			shiftAttr = ".ShiftFOP"
		elif loc=="NOP":
			selectedLocator = _selected3DSR1NOPLocator
			manualDistanceAttr = ".DistanceDesProches"
			shiftAttr = ".ShiftNOP"
			
		locatorPos= cmds.getAttr(selectedLocator+".translate")[0] #tuple
		CamPos= cmds.getAttr(_selected3DSR1Cam+".translate")[0] #tuple
		CamRot= cmds.getAttr(_selected3DSR1Cam+".rotate")[0] #tuple
		CamVectX = rotation([0,0,-1],"X", CamRot[0])
		CamVectY = rotation(CamVectX,"Y", CamRot[1])
		CamVectZ = rotation(CamVectY,"Z", CamRot[2])	
		CamVect = normerVecteur(CamVectZ)
		projectionLocator = dotProduct(CamVect , subVecteur(locatorPos , CamPos))
		shift =cmds.getAttr(_selected3DSR1Cam+shiftAttr)
		distance=projectionLocator + shift
		cmds.setAttr(_selected3DSR1Cam + manualDistanceAttr,distance)
	else:
		raise UserWarning, "First select a 3DSR1 Rig from list"
			
#-------------------------------------------------------------------------------------------------------------------------	
def CopyManualToLocatorDistanceFn(loc):
	""" Copie la distance de ManualDistanceValue dans locator <loc> """
	#print "---CopyManualToLocatorDistanceFn---"
	_selected3DSR1Cam = cmds.textScrollList('Control3DSR1rigList1', q=True, selectItem=True)[0]
	if _selected3DSR1Cam != None: 
		if loc=="ZPP":
			selectedLocator = _selected3DSR1ZPPLocator
			manualDistanceAttr = ".ManualZeroParallaxDistanceValue"
			shiftAttr = ".ShiftZPP"
		elif loc=="FOP":
			selectedLocator = _selected3DSR1FOPLocator
			manualDistanceAttr = ".DistanceDesLointains"
			shiftAttr = ".ShiftFOP"
		elif loc=="NOP":
			selectedLocator = _selected3DSR1NOPLocator
			manualDistanceAttr = ".DistanceDesProches"
			shiftAttr = ".ShiftNOP"

		distance = cmds.getAttr(_selected3DSR1Cam + manualDistanceAttr)
		CamPos= cmds.getAttr(_selected3DSR1Cam+".translate")[0] #tuple
		CamRot= cmds.getAttr(_selected3DSR1Cam+".rotate")[0] #tuple
		CamVectX = rotation([0,0,-1],"X", CamRot[0])
		CamVectY = rotation(CamVectX,"Y", CamRot[1])
		CamVectZ = rotation(CamVectY,"Z", CamRot[2])	
		CamVect = normerVecteur(CamVectZ)
		shift =cmds.getAttr(_selected3DSR1Cam+shiftAttr)
		newLocatorPos = addVecteur(CamPos, multVecteur(CamVect, distance-shift))
		cmds.setAttr (selectedLocator+".translate", newLocatorPos[0],newLocatorPos[1],newLocatorPos[2] )
	else:
		raise UserWarning, "First select a 3DSR1 Rig from list"
	
	
#-------------------------------------------------------------------------------------------------------------------------	
def screenSizeFn(item):
	#print item
	cmds.optionMenu('ControlScreenSize_Easy', e=True, value = item)
	cmds.optionMenu('ControlScreenSize', e=True, value = item)
	if item == "Computer Screen":
		myValue = 2
		cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, enable=False)
		cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, enable=False)
		cmds.setAttr (_selected3DSR1Cam+".DecalageLointain" , myValue)
	elif item == "HD TV":
		myValue = 1.5
		cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, enable=False)
		cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, enable=False)
		cmds.setAttr (_selected3DSR1Cam+".DecalageLointain" , myValue)
	elif item == "Classic Cinema":
		myValue = 1
		cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, enable=False)
		cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, enable=False)
		cmds.setAttr (_selected3DSR1Cam+".DecalageLointain" , myValue)
	elif item == "King Size Cinema":
		myValue = 0.5
		cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, enable=False)
		cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, enable=False)
		cmds.setAttr (_selected3DSR1Cam+".DecalageLointain" , myValue)
	elif item == "i-Max":
		myValue = 0.2
		cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, enable=False)
		cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, enable=False)
		cmds.setAttr (_selected3DSR1Cam+".DecalageLointain" , myValue)
	elif item == "Custom":
		cmds.attrFieldSliderGrp('ControlDecalageLointains', e=True, enable=True)
		cmds.attrFieldSliderGrp('ControlDecalageLointains_Easy', e=True, enable=True)


#-------------------------------------------------------------------------------------------------------------------------	
def stereoModeFn(item):
	#print item
	if item == "Converged":
		cmds.setAttr (_selected3DSR1Cam+".ModeCamerasParalleles", 0)
	elif item == "Parallel":
		cmds.setAttr (_selected3DSR1Cam+".ModeCamerasParalleles", 1)
		
		
#-------------------------------------------------------------------------------------------------------------------------	
def camerasModeFn(item):
	#print item
	if item == "Free":
		cmds.setAttr (_selected3DSR1Cam+".ModePositionCamerasContrainte", 0)
		cmds.setAttr (_selected3DSR1Cam+".ModeAngleCamContraint", 0)
	elif item == "Left Constraint":
		cmds.setAttr (_selected3DSR1Cam+".ModePositionCamerasContrainte", 1)
		cmds.setAttr (_selected3DSR1Cam+".ModeAngleCamContraint", 1)
	elif item == "Right Constraint":
		cmds.setAttr (_selected3DSR1Cam+".ModePositionCamerasContrainte", 2)
		cmds.setAttr (_selected3DSR1Cam+".ModeAngleCamContraint", 2)

#-------------------------------------------------------------------------------------------------------------------------			
def deleteRigFn(camera):
	global _selected3DSR1Cam
	#print "camera",camera,"_globale",_selected3DSR1Cam
	if camera==None : 
		raise UserWarning, "Select a 3DSR1 Rig to delete"
	else : 
		if camera[0]==_selected3DSR1Cam: #si la camera selectionnee est supprimee on annule la variable globale
			print"selection=globale!!!!"
			_selected3DSR1Cam=""		
		delete_3DSR1rig(camera)		#destruction de la camera
		cmds.textScrollList("Control3DSR1rigList1", e=True, removeItem=camera) #mise a jour de la liste dans l'onglet Anim Management
		cmds.textScrollList("Control3DSR1rigList1_Easy", e=True, removeItem=camera) 
		cmds.textScrollList("Control3DSR1rigList0a", e=True, removeItem=camera) #mise a jour de la liste dans l'onglet Rig Management
		cmds.textScrollList("Control3DSR1rigList0b", e=True, removeItem=camera) 		
		cmds.textScrollList("Control3DSR1rigList2", e=True, removeItem=camera) #mise a jour de la liste dans l'onglet Render Management
		

#-------------------------------------------------------------------------------------------------------------------------	
def autoFarObjectsDistanceFn():
	""" calcule la distance des lointains en fonction de tous les objets presents dans la scene """
	selectAllScene = cmds.ls( geometry=1)
	listToRemove = cmds.ls(exactType="locator")
	listToRemove.extend(cmds.ls(exactType="stereoRigFrustum"))
	
	finalList = [x for x in selectAllScene if x not in listToRemove]
	#on ajoute la camera a la liste
	finalList.append(_selected3DSR1Cam)
	#print "all objects", finalList
	if finalList ==[_selected3DSR1Cam]: #si il n'y a que la camera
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
	cmds.setAttr (_selected3DSR1Cam+".DistanceDesLointains",maxDistance)
	
	
#-------------------------------------------------------------------------------------------------------------------------	
def selectCamStereoFn2():
	""" ecrit les infos necessaires dans le scrollfield de l'onglet Render Management"""
	#print "---renderManagementTabFn---"
	stereoCam = cmds.textScrollList("Control3DSR1rigList2",q=True,selectItem=True)
	if (stereoCam==None): #pas de camera 3DSR1 selectionnee
		raise UserWarning, "No 3DSR1 selected from list"
	else :
		stereoCam=stereoCam[0]
		
		# recupere la CamRef a laquelle le 3DSR1 est associee
		associated_decomposeMatrix = cmds.listConnections (stereoCam+'.scale', d=0)
		if (associated_decomposeMatrix!=None):#si il y a un input
			associated_decomposeMatrix = associated_decomposeMatrix[0]
			if (cmds.nodeType(associated_decomposeMatrix)!="decomposeMatrix"): #si l'input n'est pas un node DecomposeMatrix
				refCam='NONE'
			else: #l'input est un node DecomposeMatrix
				associated_ref_cam = cmds.listConnections (associated_decomposeMatrix+'.inputMatrix', d=0)
				if (associated_ref_cam != None):
					refCam = associated_ref_cam[0]
				else : #la camera 3DSR1 n'est associee a aucune Camera Reference
					refCam = 'NONE'
		else: #s'il n'y a pas d'input
			refCam = 'NONE'
		
		
		t1=stereoCam
		if refCam == 'NONE':
			t2='\nNot connected to any Reference Camera\n'
		else :
			t2='\nIs connected to \n' + refCam +'\n'
		if cmds.getAttr(stereoCam+'.renderUsingFilmTranslate')==0:
			t3='\nScene Mode: Animation Mode'
		else:
			t3='\nScene Mode: Render Mode'
		if cmds.getAttr(stereoCam+'.ModeCamerasParalleles')==0:
			t4='\nStereo Mode: Convergent'
		else:
			t4='\nStereo Mode: Parallel'
		tempPositionContraite=cmds.getAttr(stereoCam+'.ModePositionCamerasContrainte')
		if tempPositionContraite == 0:
			t5='\nCamera Mode: Free'
		elif tempPositionContraite==1:
			t5='\nCamera Mode: Right Constraint'
		else:
			t5='\nCamera Mode: Left Constraint'		
		
		newText = t1+t2+t3+t4+t5
		cmds.scrollField (_scrollFieldSummary,e=True, text=newText)
	
	
#-------------------------------------------------------------------------------------------------------------------------	
def resizeWindowFn(bloc,action):
	""" resize de la fenetre en fonction des blocs(ZPP,FOP...) et de l'action (collapse ou expand)"""
	#print "---resizeWindowFn---"
	oldSize = cmds.formLayout(_ExpertAnimFormL, q=True, h=True)
	"""
	if bloc=="ZPP":
		deltaSize=135
	elif bloc=="FOP":
		deltaSize=175
	elif bloc=="NOP":
		deltaSize=170
	elif bloc=="StereoManagement":
		deltaSize=137
		
	if action=="collapse":
		newSize = oldSize #+ deltaSize
	elif action=="expand":
		newSize = oldSize #- deltaSize
	"""
	newSize = oldSize
	cmds.formLayout(_ExpertAnimFormL,e=True,h=newSize)
	
#-------------------------------------------------------------------------------------------------------------------------	
def printNewMenuItem( item ):
	print item




#---------------------------------------------------------------------
#_________________ Fonctions Vectorielles_____________________________#
#_____________________________________________________________________


def normeVecteur(V):
	result = math.sqrt(V[0]*V[0] + V[1]*V[1] + V[2]*V[2])
	return result

def normerVecteur(V):
	result = [0,0,0]
	norme = math.sqrt(V[0]*V[0] + V[1]*V[1] + V[2]*V[2])
	result[0]=V[0]/norme
	result[1]=V[1]/norme
	result[2]=V[2]/norme
	return result
	
def multVecteur(V,a):
	result = [0,0,0]
	result[0]=V[0]*a
	result[1]=V[1]*a
	result[2]=V[2]*a
	return result
	
def addVecteur(V,W):
	result = [0,0,0]
	result[0]=V[0]+W[0]
	result[1]=V[1]+W[1]
	result[2]=V[2]+W[2]
	return result
	
def subVecteur(V,W):
	result = [0,0,0]
	result[0]=V[0]-W[0]
	result[1]=V[1]-W[1]
	result[2]=V[2]-W[2]
	return result
	
def dotProduct(V,W):
	return (V[0]*W[0] + V[1]*W[1] + V[2]*W[2])
	

def rotation(myVector, myAxe, myAngle):
	"""rotation d'angle myAngle de myVector autour de MyAxe """
	result=[0,0,0]
	angle=math.radians(myAngle)
	if myAxe == "X":
		result[0] = myVector[0]
		result[1] = float(math.cos(angle)*myVector[1] - math.sin(angle)*myVector[2])
		result[2] = float(math.sin(angle)*myVector[1] + math.cos(angle)*myVector[2])
	elif myAxe == "Y":
		result[0] = math.cos(angle)*myVector[0] + math.sin(angle)*myVector[2]
		result[1] = myVector[1]
		result[2] = -math.sin(angle)*myVector[0] + math.cos(angle)*myVector[2]
	elif myAxe == "Z":
		result[0] = math.cos(angle)*myVector[0] - math.sin(angle)*myVector[1]
		result[1] = math.sin(angle)*myVector[0] + math.cos(angle)*myVector[1]
		result[2] = myVector[2]
	else:
		raise ValueError, "Axis must be X, Y or Z"
	return result

