#!/bin/sh


INSTALLPATH="/usr/bin/3dsr1LicenseServer"
ADMINPORT="3636"
LICENSEPORT="8563"


echo "Welcome to the 3DSR1 License Server installer"

echo -n "Enter the path where you want to install the server[$INSTALLPATH]:"

read INSTALLPATH_

if [ ! -n $INSTALLPATH_ ]
then
	INSTALLPATH=$INSTALLPATH_
fi

echo -n "Enter the port for the web interface[$ADMINPORT]:"

read ADMINPORT_

if [ ! -n $ADMINPORT_ ]
then
	ADMINPORT=$ADMINPORT_
fi

echo -n "Enter the port to which the plug-in will connect[$LICENSEPORT]:"

read LICENSEPORT_

if [ ! -n $LICENSEPORT_ ]
then
	LICENSEPORT=$LICENSEPORT_
fi


echo "Installing..."

if [ ! -d $INSTALLPATH ]
then
	mkdir $INSTALLPATH
fi

cp -r data/* $INSTALLPATH
rm -f $INSTALLPATH/rc.3dsr1licensed_

echo "<config licenseport=\"$LICENSEPORT\" adminport=\"$ADMINPORT\"></config>" > $INSTALLPATH/config.xml

echo "#!/bin/sh" > /etc/rc.d/rc.3dsr1licensed
echo "SERVERPATH=$INSTALLPATH" >> /etc/rc.d/rc.3dsr1licensed
cat data/rc.3dsr1licensed_ >> /etc/rc.d/rc.3dsr1licensed
chmod +x /etc/rc.d/rc.3dsr1licensed

echo `cat /etc/rc.local | grep -v 'rc.3dsr1licensed'` > /etc/rc.local
echo "/etc/rc.d/rc.3dsr1licensed start" >> /etc/rc.local

echo "Done."

/etc/rc.d/rc.3dsr1licensed start
