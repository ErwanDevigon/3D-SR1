# define installer name
outFile "./_OUTPUTS_/install_3D-SR1_LICENSE_SERVER.exe"
name "3D-SR1 License Server"


!include "MUI.nsh"
!include "nsDialogs.nsh"
!include "LogicLib.nsh"

Var JavaPath
Var ServiceCmdLine

#pages de dialogue
Var DialogLicense

#variables
Var ServerHost
Var ServerPort

Function dLicense
	!insertmacro MUI_HEADER_TEXT "License" "License Server"
	nsDialogs::Create 1018
	Pop $DialogLicense

	${If} $DialogLicense == error
		Abort
	${EndIf}

	${NSD_CreateLabel} 0 0 100% 12u "Please Configure Administration and License Port"
	Pop $0
	
	${NSD_CreateLabel} 0 18u 100% 12u "Server Administration Port"
	Pop $0
	
	${NSD_CreateText} 0 32u 100% 12u "3636"
	Pop $ServerHost
	
	${NSD_CreateLabel} 0 66u 100% 12u "Plugin Communication Port"
	Pop $0
	
	${NSD_CreateText} 0 80u 100% 12u "8563"
	Pop $ServerPort

	nsDialogs::Show

FunctionEnd

Function dLicenseLeave
	${NSD_GetText} $ServerHost $ServerHost
	${NSD_GetText} $ServerPort $ServerPort
FunctionEnd

XPStyle on

# set desktop as install directory
InstallDir "$PROGRAMFILES\3DSR1 License Server"

!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
Page custom dLicense dLicenseLeave
!insertmacro MUI_PAGE_INSTFILES

!define MUI_FINISHPAGE_RUN
!define MUI_FINISHPAGE_RUN_TEXT "Start the server"
!define MUI_FINISHPAGE_RUN_FUNCTION "LaunchServer"
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

!insertmacro MUI_LANGUAGE "English"


Function LaunchServer
			ExecWait "net start 3DSR1License"

			ExecShell "open" "http://localhost:$ServerHost"
FunctionEnd

 
# default section start
section

SetRegView 32

#recherche un fichier jvm.dll
ReadRegStr $R0 HKLM "SOFTWARE\JavaSoft\Java Runtime Environment" "CurrentVersion"
StrCmp $R0 "" java_not_found java_found
java_not_found:
Abort "Error the Java Runtime Environment was not found, you can download it from www.java.com"
java_found:
ReadRegStr $JavaPath HKLM "SOFTWARE\JavaSoft\Java Runtime Environment\$R0" "JavaHome"
StrCpy $JavaPath "$JavaPath\bin\client\jvm.dll"

# define output path
setOutPath $INSTDIR

file ..\_INPUTS_\MANUALS\3D-SR1_servermanual.pdf

file /oname=javaservice.exe ..\_INPUTS_\JAVASERVICE\JavaService.exe
file ..\_INPUTS_\LocalServerEmbedded\config.xml
 
 
 
setOutPath $INSTDIR
FileOpen $0 "config.xml" w
FileWrite $0 "<config licenseport=$\"$ServerPort$\" adminport=$\"$ServerHost$\"></config>$\r$\n"
FileClose $0
 
# define output path
setOutPath "$INSTDIR\web"

file ..\_INPUTS_\LocalServerEmbedded\web\Arrow-64.png
file ..\_INPUTS_\LocalServerEmbedded\web\Circle-green-64.png
file ..\_INPUTS_\LocalServerEmbedded\web\Circle-red-64.png
file ..\_INPUTS_\LocalServerEmbedded\web\Logo.jpg
file ..\_INPUTS_\LocalServerEmbedded\web\style.css

# define output path
setOutPath "$INSTDIR\dist"
file /oname=LocalServerEmbedded.jar ..\_INPUTS_\LocalServerEmbedded\dist\LocalServerEmbedded_out.jar

# define output path
setOutPath "$INSTDIR\dist\lib"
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

CreateDirectory "$SMPROGRAMS\3D-SR1 License Server"
CreateShortCut "$SMPROGRAMS\3D-SR1 License Server\Server Manual.lnk" "$INSTDIR\3D-SR1_servermanual.pdf"
CreateShortCut "$SMPROGRAMS\3D-SR1 License Server\Uninstall.lnk" "$INSTDIR\uninstall.exe"
CreateShortCut "$SMPROGRAMS\3D-SR1 License Server\Start Server.lnk" "net" "start 3DSR1License"
CreateShortCut "$SMPROGRAMS\3D-SR1 License Server\Configure Server.lnk" "http://localhost:$ServerHost"
CreateShortCut "$SMPROGRAMS\3D-SR1 License Server\Stop Server.lnk" "net" "stop 3DSR1License"



WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1SERVER" \
                 "DisplayName" "3D-SR1 License Server"
WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1SERVER" \
                 "UninstallString" "$\"$INSTDIR\uninstall.exe$\""

StrCpy $ServiceCmdLine "$\"$INSTDIR\javaservice.exe$\" -install 3DSR1License"
StrCpy $ServiceCmdLine "$ServiceCmdLine $\"$JavaPath$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -Djava.class.path=$\"$INSTDIR\dist\LocalServerEmbedded.jar$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -start Server.Main "
StrCpy $ServiceCmdLine "$ServiceCmdLine  -out $\"$INSTDIR\out.log$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -err $\"$INSTDIR\err.log$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -current $\"$INSTDIR$\""
StrCpy $ServiceCmdLine "$ServiceCmdLine  -auto -description $\"3DSR1 License Server$\""

#creation du service
ExecWait $ServiceCmdLine
 
# define uninstaller name
writeUninstaller $INSTDIR\uninstall.exe
 
# default section end
sectionEnd
 
# create a section to define what the uninstaller does.
# the section will always be named "Uninstall"
section "Uninstall"
 
# Always delete uninstaller first
delete $INSTDIR\uninstall.exe

#Stop et supprime le service
ExecWait "net stop 3DSR1License"
ExecWait "$\"$INSTDIR\javaservice.exe$\" -uninstall 3DSR1License"
 
# now delete installed file
delete "$INSTDIR\web\Arrow-64.png"
delete "$INSTDIR\web\Circle-green-64.png"
delete "$INSTDIR\web\Circle-red-64.png"
delete "$INSTDIR\web\Logo.jpg"
delete "$INSTDIR\web\style.css"

RmDir  "$INSTDIR\web"

delete "$INSTDIR\dist\lib\jetty-continuation-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\jetty-http-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\jetty-io-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\jetty-security-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\jetty-server-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\jetty-servlet-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\jetty-util-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\jetty-webapp-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\jetty-xml-7.1.5.v20100705.jar"
delete "$INSTDIR\dist\lib\servlet-api-2.5.jar"

RmDir  "$INSTDIR\dist\lib"

delete "$INSTDIR\dist\LocalServerEmbedded.jar"

RmDir  "$INSTDIR\dist"

delete "$INSTDIR\3D-SR1_servermanual.pdf"
delete "$INSTDIR\javaservice.exe"
delete "$INSTDIR\config.xml"
delete "$INSTDIR\record.db"
delete "$INSTDIR\err.log"
delete "$INSTDIR\out.log"

RmDir "$INSTDIR"

delete "$SMPROGRAMS\3D-SR1 License Server\Server Manual.lnk"
delete "$SMPROGRAMS\3D-SR1 License Server\Uninstall.lnk"
delete "$SMPROGRAMS\3D-SR1 License Server\Start Server.lnk"
delete "$SMPROGRAMS\3D-SR1 License Server\Configure Server.lnk"
delete "$SMPROGRAMS\3D-SR1 License Server\Stop Server.lnk"
RmDir  "$SMPROGRAMS\3D-SR1 License Server"

SetRegView 32
										
DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\3DSR1SERVER"

sectionEnd