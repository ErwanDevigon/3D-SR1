import maya.mel as mel
import maya.cmds as cmds
import os

def getReal3DSR1Path():
	return os.path.join(get3DSR1Path(), "3D-SR1").replace("\\", "/")

def create_shelf_3DSR1(myLabel, myScript):
	#get name of the top level shelf
	shelfTopLevel = mel.eval('$g= $gShelfTopLevel')
	
	#test its existence
	if cmds.tabLayout(shelfTopLevel, exists=True):
		
		userDefinedShelf = default_Shelf()

		if userDefinedShelf not in cmds.tabLayout(shelfTopLevel, query=True, childArray=True): #if the specified tab does not exist we create it
			print "The shelf %s did not exist so it was added." % userDefinedShelf
			command = 'addNewShelfTab "' + userDefinedShelf +'"'
			mel.eval(command)
	
		#set the 3DSR1 tab as parent	
		cmds.setParent(userDefinedShelf)
		if cmds.shelfLayout(userDefinedShelf, query=True, childArray=True)==None: #if the button does not already exist
			path = getReal3DSR1Path() #get path of the shelf icon
			icon = os.path.join(path, "bouton_3DSR1_Shelf_02.bmp").replace("\\", "/")
			cmds.shelfButton("shelfButton3DSR1", command=myScript, label=myLabel, annotation=myLabel, image=icon)




path = getReal3DSR1Path()
default_value_loaded = False
# load de Default_Values_UserScript_3DSR1
try:
	code_file = open(os.path.join(path, "Default_Values_UserScript_3DSR1.py").replace("\\", "/"))
	exec(code_file)
	code_file.close()				
	default_value_loaded = True
except IOError:
	pass

if not default_value_loaded:
	exec("""
def default_Shelf():
	return "_3DSR1"
""")

		
load_command = """
import maya.cmds as cmds
if not cmds.pluginInfo("st3DSR1.mll", query=True,  loaded=True ):
	print "Loading 3DSR1 plugin"
	cmds.loadPlugin("st3DSR1.mll")

if cmds.pluginInfo("st3DSR1.mll", query=True,  loaded=True ):
	cmds.st3DSR1RunUi()
"""
	
create_shelf_3DSR1(myLabel="3DSR1", myScript=load_command)