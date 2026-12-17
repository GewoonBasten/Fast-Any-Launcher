/*
 * Super Mario Sunshine Fast Any% launcher additions.
 * Licensed under the GNU GPL v2, like the rest of Nintendont.
 */
#ifndef __FASTANY_H__
#define __FASTANY_H__

#include <gctypes.h>

/* Set the fixed launcher configuration: boot the disc drive, cheats on,
 * 480p forced when a component/HDMI cable is present. */
void FastAny_Configure(const char *launchDir);

/* Check the inserted disc and write the Fast Any% codes for its version.
 * Exits back to the loader with a message if the disc is not supported. */
void FastAny_PrepareCodes(u32 diCmd);

#endif
