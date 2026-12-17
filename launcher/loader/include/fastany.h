/* Super Mario Sunshine Fast Any% launcher. GPL, like the rest of Nintendont. */
#ifndef __FASTANY_H__
#define __FASTANY_H__

#include <gctypes.h>

/* Fixed launcher settings in place of moonshine.ini and the menu. */
void FastAny_SetupIni(void);

/* Check the disc, select its version and hand the kernel the matching codes. */
void FastAny_PrepareCodes(u32 diCmd);

#endif
