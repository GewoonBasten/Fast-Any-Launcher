/*
 * Super Mario Sunshine Fast Any% launcher additions.
 * Licensed under the GNU GPL v2, like the rest of Nintendont.
 *
 * The launcher has no menu. It always boots the disc in the drive, checks
 * that it is Super Mario Sunshine (JP 1.0, US or PAL), writes the matching
 * "Fast Any%" + "Fix Manta Splitting" GCT next to the app and points the
 * kernel at it. 480p is forced when the console has a component/HDMI cable;
 * for PAL the kernel adds the Sunshine specific 480p patch (Patch.c).
 */
#include <gccore.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include "global.h"
#include "dip.h"
#include "exi.h"
#include "menu.h"
#include "ff_utf8.h"
#include "fastany.h"
#include "fastany_codes.h"

/* Folder (without device prefix) the GCT is written to, e.g. "/apps/sms_fastany/" */
static char codeDir[200] = "/";

void FastAny_Configure(const char *launchDir)
{
	/* Keep the user's own Nintendont settings (memory card, controllers, ...)
	 * when nincfg.bin exists, but never anything that could add codes or
	 * get in the way of a clean boot. */
	if (!LoadNinCFG())
	{
		memset(ncfg, 0, sizeof(NIN_CFG));
		ncfg->Magicbytes = 0x01070CF6;
		ncfg->Version = NIN_CFG_VERSION;
		ncfg->Language = NIN_LAN_AUTO;
		ncfg->MaxPads = NIN_CFG_MAXPAD;
		ncfg->MemCardBlocks = 0x2; /* 251 blocks */
		ncfg->Config = NIN_CFG_MEMCARDEMU;
		ncfg->VideoMode = NIN_VID_AUTO;
	}

	ncfg->Config &= ~(NIN_CFG_DEBUGGER | NIN_CFG_DEBUGWAIT | NIN_CFG_OSREPORT |
			NIN_CFG_LOG | NIN_CFG_ARCADE_MODE | NIN_CFG_BBA_EMU | NIN_CFG_USB |
			NIN_CFG_REMLIMIT); /* REMLIMIT = "Unlock Read Speed": always off */
	ncfg->Config |= NIN_CFG_CHEATS | NIN_CFG_CHEAT_PATH | NIN_CFG_AUTO_BOOT | NIN_CFG_SKIP_IPL;

	/* 480p needs a component cable (or an HDMI adapter that reports as one).
	 * Without it forcing progressive would give a black screen. */
	if (VIDEO_HaveComponentCable())
	{
		ncfg->Config |= NIN_CFG_FORCE_PROG;
		ncfg->VideoMode = (ncfg->VideoMode & ~(NIN_VID_FORCE | NIN_VID_FORCE_MASK)) | NIN_VID_AUTO;
	}
	else
		ncfg->Config &= ~NIN_CFG_FORCE_PROG;

	/* Cheats are read by the kernel from the device the app runs from. */
	if (launchDir && strncmp(launchDir, "usb:", 4) == 0)
		ncfg->Config |= NIN_CFG_USB;

	const char *colon = launchDir ? strchr(launchDir, ':') : NULL;
	if (colon && colon[1] == '/' && strlen(colon + 1) < sizeof(codeDir) - 16)
		strcpy(codeDir, colon + 1);
	else
		strcpy(codeDir, "/");

	memset(ncfg->GamePath, 0, sizeof(ncfg->GamePath));
	strcpy(ncfg->GamePath, "di");
	memset(ncfg->CheatPath, 0, sizeof(ncfg->CheatPath));
}

void FastAny_PrepareCodes(u32 diCmd)
{
	u8 *hdr = memalign(32, 0x800);
	if (!hdr)
		ShowMessageScreenAndExit("Out of memory.", 1);
	memset(hdr, 0, 0x20);
	DCFlushRange(hdr, 0x20);
	/* ReadRealDisc copies into hdr through the cache, so no invalidate here. */
	ReadRealDisc(hdr, 0, 0x20, diCmd);

	char id[7];
	memcpy(id, hdr, 6);
	id[6] = 0;
	u8 revision = hdr[7];
	free(hdr);

	const u8 *codes = NULL;
	u32 size = 0;
	if (memcmp(id, "GMSJ01", 6) == 0 && revision == 0)
	{
		codes = fastany_GMSJ01;
		size = sizeof(fastany_GMSJ01);
	}
	else if (memcmp(id, "GMSE01", 6) == 0)
	{
		codes = fastany_GMSE01;
		size = sizeof(fastany_GMSE01);
	}
	else if (memcmp(id, "GMSP01", 6) == 0)
	{
		codes = fastany_GMSP01;
		size = sizeof(fastany_GMSP01);
	}
	else if (memcmp(id, "GMSJ01", 6) == 0)
		ShowMessageScreenAndExit("Japanese 1.1 discs are not supported. Use JP 1.0, US or PAL.", 1);
	else
		ShowMessageScreenAndExit("Insert a Super Mario Sunshine disc (JP 1.0, US or PAL).", 1);

	char path[256];
	snprintf(path, sizeof(path), "%s:%sfastany_%s.gct", GetRootDevice(), codeDir, id);
	gprintf("FastAny: writing %u bytes of codes to %s\r\n", size, path);

	FIL f;
	UINT wrote = 0;
	if (f_open_char(&f, path, FA_WRITE | FA_CREATE_ALWAYS) != FR_OK)
		ShowMessageScreenAndExit("Could not write the Fast Any% codes to the SD/USB device.", 1);
	FRESULT res = f_write(&f, codes, size, &wrote);
	f_close(&f);
	if (res != FR_OK || wrote != size)
		ShowMessageScreenAndExit("Could not write the Fast Any% codes to the SD/USB device.", 1);

	/* The kernel opens this path on its own device, without the "sd:" prefix. */
	snprintf(ncfg->CheatPath, sizeof(ncfg->CheatPath), "%sfastany_%s.gct", codeDir, id);
	ncfg->Config |= NIN_CFG_CHEATS | NIN_CFG_CHEAT_PATH;
}
