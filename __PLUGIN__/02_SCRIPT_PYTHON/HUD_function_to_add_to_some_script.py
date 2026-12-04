
def create3DSR1HUD():
	""" Fonction a appeler lorsque le bouton RENDER MODE est presse """
	if not cmds.headsUpDisplay('HUD3DSR1', exists=True):
		freeBlock = cmds.headsUpDisplay(nfb=0) #in section 0
		cmds.headsUpDisplay( 'HUD3DSR1', label='Inaccurate view in RENDER MODE. Switch to ANIM MODE in 3D-SR1 Interface', s=2, b=freeBlock, ba='right')
		maya.mel.eval('warning "You must use RENDER MODE when rendering parallel stereo cameras.";')
		maya.mel.eval('warning "When RENDER MODE is on, the display in the viewport is not accurate.";')


def delete3DSR1HUD():
	""" Fonction a appeler lorsque le bouton ANIM MODE est presse """
	if cmds.headsUpDisplay('HUD3DSR1', exists=True):
		cmds.headsUpDisplay( 'HUD3DSR1', rem=True)


