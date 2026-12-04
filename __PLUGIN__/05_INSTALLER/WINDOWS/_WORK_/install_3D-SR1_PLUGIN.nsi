# define installer name
outFile "../_OUTPUTS_/install_3D-SR1_PLUGIN.exe"
name "3D-SR1_Plug-in"


!include "MUI.nsh"
!include "nsDialogs.nsh"
!include "LogicLib.nsh"

#pages de dialogue
Var DialogLicense
Var DialogVersion

#variables
Var ServerHost
Var ServerPort
Var MayaVersion

Var TmpDir
Var MayaDir
Var DataPath

Function dLicense
	!insertmacro MUI_HEADER_TEXT "License" "License Server"
	nsDialogs::Create 1018
	Pop $DialogLicense

	${If} $DialogLicense == error
		Abort
	${EndIf}

	${NSD_CreateLabel} 0 0 100% 12u "Please enter the license server informations"
	Pop $0
	
	${NSD_CreateLabel} 0 18u 100% 12u "Server hostname"
	Pop $0
	
	${NSD_CreateText} 0 32u 100% 12u "localhost"
	Pop $ServerHost
	
	${NSD_CreateLabel} 0 66u 100% 12u "Server port"
	Pop $0
	
	${NSD_CreateText} 0 80u 100% 12u "8563"
	Pop $ServerPort

	nsDialogs::Show

FunctionEnd

Function dLicenseLeave
	${NSD_GetText} $ServerHost $ServerHost
	${NSD_GetText} $ServerPort $ServerPort
FunctionEnd

Function dVersion
	!insertmacro MUI_HEADER_TEXT "Maya version" "Choose the version of maya for which you to wish to install the plugin"
	nsDialogs::Create 1018
	Pop $DialogVersion

	${If} $DialogVersion == error
		Abort
	${EndIf}

	${NSD_CreateLabel} 0 0 100% 12u "Select your Maya Version"
	Pop $0

	${NSD_CreateDropList} 0 20 80% 12u ""
	Pop $MayaVersion
	
	${NSD_CB_AddString} $MayaVersion "2009 x86"
	${NSD_CB_AddString} $MayaVersion "2009 x64"
	${NSD_CB_AddString} $MayaVersion "2010 x86"
	${NSD_CB_AddString} $MayaVersion "2010 x64"
	${NSD_CB_AddString} $MayaVersion "2011 x86"
	${NSD_CB_AddString} $MayaVersion "2011 x64"

	nsDialogs::Show

FunctionEnd

Function dVersionLeave
	SendMessage $MayaVersion ${CB_GETCURSEL} 0 0 $MayaVersion
FunctionEnd

Function dir_pre
				IntCmp $MayaVersion 0 RetrieveMaya2009
				IntCmp $MayaVersion 1 RetrieveMaya2009_x64
				IntCmp $MayaVersion 2 RetrieveMaya2010
				IntCmp $MayaVersion 3 RetrieveMaya2010_x64
				IntCmp $MayaVersion 4 RetrieveMaya2011
				IntCmp $MayaVersion 5 RetrieveMaya2011_x64
				
				MessageBox MB_OK "Error, you must select a maya version"

	RetrieveMaya2009:
			SetRegView 32
			ReadRegStr $MayaDir HKLM \
			"SOFTWARE\Autodesk\Maya\2009\Setup\InstallPath" "MAYA_INSTALL_LOCATION"
			
			Goto RetrieveEnd

	RetrieveMaya2010:
			SetRegView 32
			ReadRegStr $MayaDir HKLM \
			"SOFTWARE\Autodesk\Maya\2010\Setup\InstallPath" "MAYA_INSTALL_LOCATION"
			
			Goto RetrieveEnd

	RetrieveMaya2011:
			SetRegView 32
			ReadRegStr $MayaDir HKLM \
			"SOFTWARE\Autodesk\Maya\2011\Setup\InstallPath" "MAYA_INSTALL_LOCATION"
			
			Goto RetrieveEnd

	RetrieveMaya2009_x64:
			SetRegView 64
			ReadRegStr $MayaDir HKLM \
			"SOFTWARE\Autodesk\Maya\2009\Setup\InstallPath" "MAYA_INSTALL_LOCATION"
			
			Goto RetrieveEnd

	RetrieveMaya2010_x64:
			SetRegView 64
			ReadRegStr $MayaDir HKLM \
			"SOFTWARE\Autodesk\Maya\2010\Setup\InstallPath" "MAYA_INSTALL_LOCATION"
			
			Goto RetrieveEnd
			
	RetrieveMaya2011_x64:
			SetRegView 64
			ReadRegStr $MayaDir HKLM \
			"SOFTWARE\Autodesk\Maya\2011\Setup\InstallPath" "MAYA_INSTALL_LOCATION"
			
			Goto RetrieveEnd
			
	RetrieveEnd:
			StrCpy $TmpDir	"\bin\plug-ins" 5000 1
			StrCpy $INSTDIR "$MayaDir$TmpDir"
FunctionEnd


XPStyle on

# set desktop as install directory
InstallDir $DESKTOP

!insertmacro MUI_PAGE_WELCOME
Page custom dVersion dVersionLeave
!define MUI_PAGE_CUSTOMFUNCTION_PRE dir_pre
!insertmacro MUI_PAGE_DIRECTORY
Page custom dLicense dLicenseLeave
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

!insertmacro MUI_LANGUAGE "English"
 
# default section start
section
 
# define output path
setOutPath $INSTDIR
 
# specify file to go in output path

IntCmp $MayaVersion 0 Maya2009
IntCmp $MayaVersion 1 Maya2009_x64
IntCmp $MayaVersion 2 Maya2010
IntCmp $MayaVersion 3 Maya2010_x64
IntCmp $MayaVersion 4 Maya2011
IntCmp $MayaVersion 5 Maya2011_x64

Maya2009:
file /oname=st3DSR1.mll ..\..\..\04_COMPILATION\_OUTPUTS_\maya_2009\st3DSR1_2009_32.mll
goto EndMaya

Maya2009_x64:
file /oname=st3DSR1.mll ..\..\..\04_COMPILATION\_OUTPUTS_\maya_2009\st3DSR1_2009_64.mll
goto EndMaya

Maya2010:
file /oname=st3DSR1.mll ..\..\..\04_COMPILATION\_OUTPUTS_\maya_2010\st3DSR1_2010_32.mll
goto EndMaya

Maya2010_x64:
file /oname=st3DSR1.mll ..\..\..\04_COMPILATION\_OUTPUTS_\maya_2010\st3DSR1_2010_64.mll
goto EndMaya

Maya2011:
file /oname=st3DSR1.mll ..\..\..\04_COMPILATION\_OUTPUTS_\maya_2011\st3DSR1_2011_32.mll
goto EndMaya

Maya2011_x64:
file /oname=st3DSR1.mll ..\..\..\04_COMPILATION\_OUTPUTS_\maya_2011\st3DSR1_2011_64.mll
goto EndMaya

EndMaya:

setOutPath "$INSTDIR\3D-SR1"

FileOpen $0 "servercmdline.txt" w
FileWrite $0 "$\r$\n"
FileClose $0

file ..\_INPUTS_\IMG\bouton_3DSR1_Shelf_02.bmp
file ..\..\..\02_SCRIPT_PYTHON\Camera_Creation_UserScript_3DSR1.py
file ..\..\..\02_SCRIPT_PYTHON\Camera_Deletion_UserScript_3DSR1.py
file ..\..\..\02_SCRIPT_PYTHON\Default_Values_UserScript_3DSR1.py
file ..\_INPUTS_\MANUALS\3D-SR1_usermanual.pdf

StrCpy $DataPath "$INSTDIR\3D-SR1\LIC\"
FileOpen $0 "datapath.txt" w
FileWrite $0 "$DataPath$\r$\n"
FileClose $0

setOutPath "$INSTDIR\3D-SR1\LIC\"
FileOpen $0 "license.txt" w
FileWrite $0 "$ServerHost$\r$\n"
FileWrite $0 "$ServerPort$\r$\n"
FileClose $0


SetRegView 32

WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1" \
                 "DisplayName" "3D-SR1"
WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1" \
                 "UninstallString" "$\"$INSTDIR\3D-SR1\uninstall.exe$\""
								 
CreateDirectory "$SMPROGRAMS\3D-SR1"
CreateShortCut "$SMPROGRAMS\3D-SR1\User Manual.lnk" "$INSTDIR\3D-SR1\3D-SR1_usermanual.pdf"
CreateShortCut "$SMPROGRAMS\3D-SR1\Uninstall.lnk" "$INSTDIR\3D-SR1\uninstall.exe"
 
# define uninstaller name
writeUninstaller $INSTDIR\3D-SR1\uninstall.exe
 
# default section end
sectionEnd
 
# create a section to define what the uninstaller does.
# the section will always be named "Uninstall"
section "Uninstall"
 
# Always delete uninstaller first
delete "$INSTDIR\uninstall.exe"
 
# now delete installed file

delete "$INSTDIR\LIC\license.txt"
delete "$INSTDIR\..\st3DSR1.mll"
delete "$INSTDIR\servercmdline.txt"
delete "$INSTDIR\datapath.txt"
delete "$INSTDIR\bouton_3DSR1_Shelf_02.bmp"
delete "$INSTDIR\Camera_Creation_UserScript_3DSR1.py"
delete "$INSTDIR\Camera_Deletion_UserScript_3DSR1.py"
delete "$INSTDIR\Default_Values_UserScript_3DSR1.py"
delete "$INSTDIR\3D-SR1_usermanual.pdf"
RmDir  "$INSTDIR\LIC"


delete "$SMPROGRAMS\3D-SR1\User Manual.lnk"
delete "$SMPROGRAMS\3D-SR1\Uninstall.lnk"
RmDir  "$SMPROGRAMS\3D-SR1"

SetRegView 32
										
DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1"

RmDir "$INSTDIR"
 
sectionEnd