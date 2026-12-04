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
CND_CONF=Release
CND_DISTDIR=dist

# Include project Makefile
include Makefile

# Object Directory
OBJECTDIR=build/${CND_CONF}/${CND_PLATFORM}

# Object Files
OBJECTFILES= \
	${OBJECTDIR}/st3dsr1_maya_entry.o \
	${OBJECTDIR}/st3DSR1Cmd.o \
	${OBJECTDIR}/streamcipher.o \
	${OBJECTDIR}/vector3d.o \
	${OBJECTDIR}/st3dsr1compute.o \
	${OBJECTDIR}/stpythoncode.o \
	${OBJECTDIR}/referential.o \
	${OBJECTDIR}/st3DSR1Node.o

# C Compiler Flags
CFLAGS=

# CC Compiler Flags
CCFLAGS=-D_MAYA_BUILD -DLINUX -DREQUIRE_IOSTREAM -D_BOOL `wx-config --cxxflags`  
CXXFLAGS=-D_MAYA_BUILD -DLINUX -DREQUIRE_IOSTREAM -D_BOOL `wx-config --cxxflags`  

# Fortran Compiler Flags
FFLAGS=

# Assembler Flags
ASFLAGS=

# Link Libraries and Options
LDLIBSOPTIONS=-L/usr/autodesk/maya2011-x64/lib

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	${MAKE}  -f nbproject/Makefile-Release.mk /mnt/hgfs/save/codelinux/setup/data/st3DSR1_2011.so

/mnt/hgfs/save/codelinux/setup/data/st3DSR1_2011.so: ${OBJECTFILES}
	${MKDIR} -p /mnt/hgfs/save/codelinux/setup/data
	${LINK.cc} `wx-config --libs` -lOpenMaya -shared -o /mnt/hgfs/save/codelinux/setup/data/st3DSR1_2011.so -fPIC  ${OBJECTFILES} ${LDLIBSOPTIONS} 

${OBJECTDIR}/st3dsr1_maya_entry.o: nbproject/Makefile-${CND_CONF}.mk st3dsr1_maya_entry.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -I/usr/autodesk/maya2011-x64/include -fPIC  -MMD -MP -MF $@.d -o ${OBJECTDIR}/st3dsr1_maya_entry.o st3dsr1_maya_entry.cpp

${OBJECTDIR}/st3DSR1Cmd.o: nbproject/Makefile-${CND_CONF}.mk st3DSR1Cmd.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -I/usr/autodesk/maya2011-x64/include -fPIC  -MMD -MP -MF $@.d -o ${OBJECTDIR}/st3DSR1Cmd.o st3DSR1Cmd.cpp

${OBJECTDIR}/streamcipher.o: nbproject/Makefile-${CND_CONF}.mk streamcipher.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -I/usr/autodesk/maya2011-x64/include -fPIC  -MMD -MP -MF $@.d -o ${OBJECTDIR}/streamcipher.o streamcipher.cpp

${OBJECTDIR}/vector3d.o: nbproject/Makefile-${CND_CONF}.mk vector3d.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -I/usr/autodesk/maya2011-x64/include -fPIC  -MMD -MP -MF $@.d -o ${OBJECTDIR}/vector3d.o vector3d.cpp

${OBJECTDIR}/st3dsr1compute.o: nbproject/Makefile-${CND_CONF}.mk st3dsr1compute.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -I/usr/autodesk/maya2011-x64/include -fPIC  -MMD -MP -MF $@.d -o ${OBJECTDIR}/st3dsr1compute.o st3dsr1compute.cpp

${OBJECTDIR}/stpythoncode.o: nbproject/Makefile-${CND_CONF}.mk stpythoncode.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -I/usr/autodesk/maya2011-x64/include -fPIC  -MMD -MP -MF $@.d -o ${OBJECTDIR}/stpythoncode.o stpythoncode.cpp

${OBJECTDIR}/referential.o: nbproject/Makefile-${CND_CONF}.mk referential.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -I/usr/autodesk/maya2011-x64/include -fPIC  -MMD -MP -MF $@.d -o ${OBJECTDIR}/referential.o referential.cpp

${OBJECTDIR}/st3DSR1Node.o: nbproject/Makefile-${CND_CONF}.mk st3DSR1Node.cpp 
	${MKDIR} -p ${OBJECTDIR}
	${RM} $@.d
	$(COMPILE.cc) -O2 -I/usr/autodesk/maya2011-x64/include -fPIC  -MMD -MP -MF $@.d -o ${OBJECTDIR}/st3DSR1Node.o st3DSR1Node.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r build/Release
	${RM} /mnt/hgfs/save/codelinux/setup/data/st3DSR1_2011.so

# Subprojects
.clean-subprojects:

# Enable dependency checking
.dep.inc: .depcheck-impl

include .dep.inc
