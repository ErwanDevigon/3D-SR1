# Copyright (C) 2009-2026 Erwan Devigon
# (formerly SARL Supamonks)
#
# SPDX-License-Identifier: MIT

# file name : Camera_Creation_UserScript_3DSR1.py

# This script enables the user to control the name of the 3DSR1 rig when it is created.
# User can change the content of the rig_3dsr1_creation_UserFn fonction. That function must return the 
# This script file must be stored in a folder referenced in Maya PYTHONPATH



#------------------------------------------------------------------------------------
# --------- USER FONCTION EXECUTED WHEN A 3DSR1 IS CREATED
#------------------------------------------------------------------------------------

def rig_3dsr1_creation_UserFn():
	""" 
	Sets the name of the group of the 3DSR1 stereo cameras rig. 
	Here, users can manage different rig names, for example depending on the projet.
	If nothing is added and this function return "" (empty character string), then the default rig name specified in the file Default_Values_UserScript_3DSR1.py
	""" 
	
	name = ""
	
	# User code start

	# User code end
	
	return name

