# edit this if your maya installation is somewhere else.
MAYA_LOCATION2009 = /usr/autodesk/maya2009-x64
MAYA_LOCATION2010 = /usr/autodesk/maya2010-x64
MAYA_LOCATION2011 = /usr/autodesk/maya2011-x64

C++ = g++
CFLAGS = -O3 -pipe -D_BOOL -D_MAYA_BUILD -DLINUX -DREQUIRE_IOSTREAM -ffast-math -fPIC
C++FLAGS = $(CFLAGS) `wx-config --cxxflags` -shared

INCLUDES = -I$(MAYA_LOCATION2011)/include -I/usr/include/wx-2.8
LD = $(C++) $(C++FLAGS)

# add more libs if you need to for your plugin
LIBS = -L$(MAYA_LOCATION2011)/lib -lOpenMaya -lboost_thread-mt `wx-config --libs`

.SUFFIXES: .o .cpp


.cpp.o:
	$(C++) $(INCLUDES) $(C++FLAGS) -c $<

st3DSR1_2011.so: licensehandler.o  referential.o  st3DSR1Cmd.o  st3dsr1compute.o   st3DSR1Node.o  st3DSR1Ui.o  st3dsr1_maya_entry.o  stapp.o  stbase64.o  stbutton.o  stimgfarm.o  stjob.o  stjobdispatchercmd.o  stjoblistener.o  stlogo.o  stmayaexecute.o  stpythoncode.o  streamcipher.o  sttogglebutton.o  stuiframe.o  stuilocator.o  stvaluectrl.o  vector3d.o  
	-rm -f $@
	$(LD) -o $@  licensehandler.o  referential.o   st3DSR1Cmd.o  st3dsr1compute.o   st3DSR1Node.o  st3DSR1Ui.o  st3dsr1_maya_entry.o  stapp.o  stbase64.o  stbutton.o  stimgfarm.o  stjob.o  stjobdispatchercmd.o  stjoblistener.o  stlogo.o  stmayaexecute.o  stpythoncode.o  streamcipher.o  sttogglebutton.o  stuiframe.o  stuilocator.o  stvaluectrl.o  vector3d.o  $(LIBS)

clean:
	-rm *.o *~

all: maya2011

maya2011: st3DSR1_2011.so
	cp st3DSR1_2011.so $(MAYA_LOCATION2011)/bin/plug-ins/st3DSR1.so

