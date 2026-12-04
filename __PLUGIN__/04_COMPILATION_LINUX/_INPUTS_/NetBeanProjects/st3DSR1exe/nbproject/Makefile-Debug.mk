#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Environment
MKDIR=mkdir
CP=cp
CCADMIN=CCadmin
RANLIB=ranlib
CC=gcc
CCC=g++
CXX=g++
FC=
AS=as

# Macros
CND_PLATFORM=GNU-Linux-x86
CND_CONF=Debug
CND_DISTDIR=dist

# Include project Makefile
include Makefile

# Object Directory
OBJECTDIR=build/${CND_CONF}/${CND_PLATFORM}

# Object Files
OBJECTFILES= \
	${OBJECTDIR}/stuilocator.o \
	${OBJECTDIR}/stjoblistener.o \
	${OBJECTDIR}/stjobdispatchercmd.o \
	${OBJECTDIR}/streamcipher.o \
	${OBJECTDIR}/stimgfarm.o \
	${OBJECTDIR}/stapp.o \
	${OBJECTDIR}/vector3d.o \
	${OBJECTDIR}/guidGen.o \
	${OBJECTDIR}/licensehandler.o \
	${OBJECTDIR}/referential.o \
	${OBJECTDIR}/attrCache.o \
	${OBJECTDIR}/stvaluectrl.o \
	${OBJECTDIR}/stbutton.o \
	${OBJECTDIR}/stmayaexecute.o \
	${OBJECTDIR}/sttogglebutton.o \
	${OBJECTDIR}/stMayaCom.o \
	${OBJECTDIR}/stlogo.o \
	${OBJECTDIR}/stuiframe.o \
	${OBJECTDIR}/stjob.o

# C Compiler Flags
CFLAGS=

# CC Compiler Flags
CCFLAGS=`wx-config --cxxflags` 
CXXFLAGS=`wx-config --cxxflags` 

# Fortran Compiler Flags
FFLAGS=

# Assembler Flags
ASFLAGS=

# Link Libraries and Options
LDLIBSOPTIONS=

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	${MAKE}  -f nbproject/Makefile-Debug.mk /usr/autodesk/maya2011-x64/bin/plug-ins/3D-SR1/st3dsr1exe

/usr/autodesk/maya2011-x64/bin/plug-ins/3D-SR1/st3dsr1exe: ${OBJECTFILES}
	${MKDIR} -p /usr/autodesk/maya2011-x64/bin/plug-ins/3D-SR1
	${LINK.cc} `wx-config --libs` -o /usr/autodesk/maya2011-x64/bin/plug-ins/3D-SR1/st3dsr1exe  ${OBJECTFILES} ${LDLIBSOPTIONS} 

${OBJECTDIR}/stuilocator.o: nbproject/Makefile-${CND_CONF}.mk stuilocator.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stuilocator.o stuilocator.cpp

${OBJECTDIR}/stjoblistener.o: nbproject/Makefile-${CND_CONF}.mk stjoblistener.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stjoblistener.o stjoblistener.cpp

${OBJECTDIR}/stjobdispatchercmd.o: nbproject/Makefile-${CND_CONF}.mk stjobdispatchercmd.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stjobdispatchercmd.o stjobdispatchercmd.cpp

${OBJECTDIR}/streamcipher.o: nbproject/Makefile-${CND_CONF}.mk streamcipher.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/streamcipher.o streamcipher.cpp

${OBJECTDIR}/stimgfarm.o: nbproject/Makefile-${CND_CONF}.mk stimgfarm.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stimgfarm.o stimgfarm.cpp

${OBJECTDIR}/stapp.o: nbproject/Makefile-${CND_CONF}.mk stapp.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stapp.o stapp.cpp

${OBJECTDIR}/vector3d.o: nbproject/Makefile-${CND_CONF}.mk vector3d.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/vector3d.o vector3d.cpp

${OBJECTDIR}/guidGen.o: nbproject/Makefile-${CND_CONF}.mk guidGen.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/guidGen.o guidGen.cpp

${OBJECTDIR}/licensehandler.o: nbproject/Makefile-${CND_CONF}.mk licensehandler.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/licensehandler.o licensehandler.cpp

${OBJECTDIR}/referential.o: nbproject/Makefile-${CND_CONF}.mk referential.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/referential.o referential.cpp

${OBJECTDIR}/attrCache.o: nbproject/Makefile-${CND_CONF}.mk attrCache.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/attrCache.o attrCache.cpp

${OBJECTDIR}/stvaluectrl.o: nbproject/Makefile-${CND_CONF}.mk stvaluectrl.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stvaluectrl.o stvaluectrl.cpp

${OBJECTDIR}/stbutton.o: nbproject/Makefile-${CND_CONF}.mk stbutton.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stbutton.o stbutton.cpp

${OBJECTDIR}/stmayaexecute.o: nbproject/Makefile-${CND_CONF}.mk stmayaexecute.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stmayaexecute.o stmayaexecute.cpp

${OBJECTDIR}/sttogglebutton.o: nbproject/Makefile-${CND_CONF}.mk sttogglebutton.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/sttogglebutton.o sttogglebutton.cpp

${OBJECTDIR}/stMayaCom.o: nbproject/Makefile-${CND_CONF}.mk stMayaCom.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stMayaCom.o stMayaCom.cpp

${OBJECTDIR}/stlogo.o: nbproject/Makefile-${CND_CONF}.mk stlogo.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stlogo.o stlogo.cpp

${OBJECTDIR}/stuiframe.o: nbproject/Makefile-${CND_CONF}.mk stuiframe.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stuiframe.o stuiframe.cpp

${OBJECTDIR}/stjob.o: nbproject/Makefile-${CND_CONF}.mk stjob.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -g -I/usr/include/wx-2.8 -MMD -MP -MF $@.d -o ${OBJECTDIR}/stjob.o stjob.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r build/Debug
	${RM} /usr/autodesk/maya2011-x64/bin/plug-ins/3D-SR1/st3dsr1exe

# Subprojects
.clean-subprojects:

# Enable dependency checking
.dep.inc: .depcheck-impl

include .dep.inc
