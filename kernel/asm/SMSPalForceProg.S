#include <asm.h>

# Super Mario Sunshine PAL (GMSP01): force 480p progressive.
# Called with bl from inside VIConfigure, replacing "addi r31,r3,0".
# r3 = GXRenderModeObj* about to be configured.

SMSPalForceProg:
	li	%r0, 2			# viTVmode = VI_TVMODE_NTSC_PROG
	stw	%r0, 0x00(%r3)
	li	%r0, 0
	stw	%r0, 0x14(%r3)		# xFBmode = VI_XFBMODE_SF
	stb	%r0, 0x18(%r3)		# field_rendering = GX_FALSE
	addi	%r31, %r3, 0		# replaced instruction
	blr
