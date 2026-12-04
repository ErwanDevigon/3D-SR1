# define installer name
outFile "./_OUTPUTS_/install_3D-SR1_BUNDLE.exe"
name "3D-SR1_Bundle"


!include "MUI.nsh"
!include "nsDialogs.nsh"
!include "LogicLib.nsh"

Var DialogVersion

Var MayaVersion

Var TmpDir
Var MayaDir

Var JavaPath
Var DataPath
Var ServiceCmdLine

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
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH


!insertmacro MUI_LANGUAGE "English"
 
# default section start
section

SetRegView 32

ReadRegStr $R0 HKLM "SOFTWARE\JavaSoft\Java Runtime Environment" "CurrentVersion"
StrCmp $R0 "" java_not_found java_found
java_not_found:
Abort "Error the Java Runtime Environment was not found, you can download it from www.java.com"
java_found:
ReadRegStr $JavaPath HKLM "SOFTWARE\JavaSoft\Java Runtime Environment\$R0" "JavaHome"
StrCpy $JavaPath "$JavaPath\bin\client\jvm.dll"
 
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


StrCpy $DataPath "$INSTDIR\3D-SR1\LIC\"
FileOpen $0 "datapath.txt" w
FileWrite $0 "$DataPath$\r$\n"
FileClose $0

setOutPath "$INSTDIR\3D-SR1\LIC\"
FileOpen $0 "license.txt" w
FileWrite $0 "localhost$\r$\n"
FileWrite $0 "8563$\r$\n"
FileClose $0

file ..\_INPUTS_\MANUALS\3D-SR1_usermanual.pdf
file ..\_INPUTS_\MANUALS\3D-SR1_servermanual.pdf

setOutPath "$INSTDIR\3D-SR1\server"

file /oname=javaservice.exe ..\_INPUTS_\JAVASERVICE\JavaService.exe
file ..\_INPUTS_\LocalServerEmbedded\config.xml

# define output path
setOutPath "$INSTDIR\3D-SR1\server\web"

file ..\_INPUTS_\LocalServerEmbedded\web\Arrow-64.png
file ..\_INPUTS_\LocalServerEmbedded\web\Circle-green-64.png
file ..\_INPUTS_\LocalServerEmbedded\web\Circle-red-64.png
file ..\_INPUTS_\LocalServerEmbedded\web\Logo.jpg
file ..\_INPUTS_\LocalServerEmbedded\web\style.css

# define output path
setOutPath "$INSTDIR\3D-SR1\server\dist"
file /oname=LocalServerEmbedded.jar ..\_INPUTS_\LocalServerEmbedded\dist\LocalServerEmbedded_out.jar

# define output path
setOutPath "$INSTDIR\3D-SR1\server\dist\lib"
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-continuation-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-http-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-io-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-security-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-server-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-servlet-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-util-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-webapp-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\jetty-xml-7.1.5.v20100705.jar
file ..\_INPUTS_\LocalServerEmbedded\dist\lib\servlet-api-2.5.jar

SetRegView 32

CreateDirectory "$SMPROGRAMS\3D-SR1"
CreateShortCut "$SMPROGRAMS\3D-SR1\User Manual.lnk" "$INSTDIR\3D-SR1\3D-SR1_usermanual.pdf"
CreateShortCut "$SMPROGRAMS\3D-SR1\Server Manual.lnk" "$INSTDIR\3D-SR1\3D-SR1_servermanual.pdf"
CreateShortCut "$SMPROGRAMS\3D-SR1\Uninstall.lnk" "$INSTDIR\3D-SR1\uninstall.exe"
CreateShortCut "$SMPROGRAMS\3D-SR1\Run License Server.lnk" "net" "start 3DSR1License"
CreateShortCut "$SMPROGRAMS\3D-SR1\Configure License Server.lnk" "http://localhost:3636"
CreateShortCut "$SMPROGRAMS\3D-SR1\Stop License Server.lnk" "net" "stop 3DSR1License"

WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1SERVER" \
                 "DisplayName" "3D-SR1 License Server"
WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1SERVER" \
                 "UninstallString" "$\"$INSTDIR\3D-SR1\uninstall.exe$\""

#generatio nde la ligne de commande pour creer le service
StrCpy $ServiceCmdLine "$\"$INSTDIR\3D-SR1\server\javaservice.exe$\" -install 3DSR1License"
StrCpy $ServiceCmdLine "$ServiceCmdLine $\"$JavaPath$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -Djava.class.path=$\"$INSTDIR\3D-SR1\server\dist\LocalServerEmbedded.jar$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -manual -start Server.Main"
StrCpy $ServiceCmdLine "$ServiceCmdLine  -out $\"$INSTDIR\3D-SR1\server\out.log$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -err $\"$INSTDIR\3D-SR1\server\err.log$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -current $\"$INSTDIR\3D-SR1\server$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -description $\"3DSR1 License Server$\""

#creation du service
ExecWait $ServiceCmdLine
 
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
delete "$INSTDIR\LIC\3D-SR1_servermanual.pdf"
delete "$INSTDIR\LIC\3D-SR1_usermanual.pdf"

RmDir "$INSTDIR\LIC"

#Stop et supprime le service
ExecWait "net stop 3DSR1License"
ExecWait "$\"$INSTDIR\server\javaservice.exe$\" -uninstall 3DSR1License"

delete "$INSTDIR\..\st3DSR1.mll"


delete "$INSTDIR\bouton_3DSR1_Shelf_02.bmp"
delete "$INSTDIR\Camera_Creation_UserScript_3DSR1.py"
delete "$INSTDIR\Camera_Deletion_UserScript_3DSR1.py"
delete "$INSTDIR\Default_Values_UserScript_3DSR1.py"


delete "$INSTDIR\server\web\Arrow-64.png"
delete "$INSTDIR\server\web\Circle-green-64.png"
delete "$INSTDIR\server\web\Circle-red-64.png"
delete "$INSTDIR\server\web\Logo.jpg"
delete "$INSTDIR\server\web\style.css"

RmDir  "$INSTDIR\server\web"

delete "$INSTDIR\server\dist\lib\jetty-continuation-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\jetty-http-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\jetty-io-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\jetty-security-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\jetty-server-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\jetty-servlet-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\jetty-util-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\jetty-webapp-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\jetty-xml-7.1.5.v20100705.jar"
delete "$INSTDIR\server\dist\lib\servlet-api-2.5.jar"

RmDir  "$INSTDIR\server\dist\lib"

delete "$INSTDIR\server\dist\LocalServerEmbedded.jar"


RmDir  "$INSTDIR\server\dist"

delete "$INSTDIR\server\javaservice.exe"
delete "$INSTDIR\server\config.xml"
delete "$INSTDIR\server\record.db"
delete "$INSTDIR\server\err.log"
delete "$INSTDIR\server\out.log"

RmDir  "$INSTDIR\server"

delete "$INSTDIR\datapath.txt"
delete "$INSTDIR\3D-SR1_usermanual.pdf"
delete "$INSTDIR\3D-SR1_servermanual.pdf"
delete "$INSTDIR\servercmdline.txt"

delete "$SMPROGRAMS\3D-SR1\User Manual.lnk"
delete "$SMPROGRAMS\3D-SR1\Server Manual.lnk"
delete "$SMPROGRAMS\3D-SR1\Uninstall.lnk"
delete "$SMPROGRAMS\3D-SR1\Run License Server.lnk"
delete "$SMPROGRAMS\3D-SR1\Configure License Server.lnk"
delete "$SMPROGRAMS\3D-SR1\Stop License Server.lnk"
RmDir  "$SMPROGRAMS\3D-SR1"

RmDir "$INSTDIR"

SetRegView 32
										
DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1"
sectionEnd