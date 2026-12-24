/*
 * Super Mario Sunshine Fast Any% launcher.
 * GPL, like the rest of Nintendont.
 *
 * No menu and no ini: the disc drive is always booted, read speed unlock is
 * always off, 480p is always forced, and the
 * "Fast Any%" + "Fix Manta Splitting" codes for the disc's version are
 * written next to the app and handed to the kernel.
 */
#include <gccore.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>
#include <unistd.h>
#include "global.h"
#include "exi.h"
#include "dip.h"
#include "menu.h"
#include "ff_utf8.h"
#include "SusamuneIni.h"
#include "fastany.h"
#include "fastany_codes.h"

extern char launch_dir[];

void FastAny_SetupIni(void)
{
	int v;

	memset(&gIni, 0, sizeof(gIni));
	gIni.version = SUSA_VER_PAL; /* replaced by the disc's version once read */
	for (v = 0; v < SUSA_VER_COUNT; v++)
		strcpy(gIni.path[v], SUSA_PATH_DISC);
	gIni.autoboot = 1;
	gIni.nativeControls = 0;
	gIni.unlockReadSpeed = 0;
	gIni.enableCheats = 1;
	gIni.forceProgressive = 1; /* always, like Moonshine: cable detection is unreliable with HDMI adapters */
	gIni.disableRumble = 0;
	gIni.powerButtonShutdown = 1;
	gIni.language = NIN_LAN_AUTO;
}

void FastAny_PrepareCodes(u32 diCmd)
{
	/* Give the drive a moment to settle, like the time spent in a menu. */
	usleep(2000000);

	u8 *hdr = memalign(32, 0x800);
	if (!hdr)
		ShowMessageScreenAndExit("Out of memory.", 1);
	memset(hdr, 0, 0x20);
	DCFlushRange(hdr, 0x20);
	/* ReadRealDisc copies into hdr through the cache, so no invalidate. */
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
		gIni.version = SUSA_VER_JP;
		codes = fastany_GMSJ01;
		size = sizeof(fastany_GMSJ01);
	}
	else if (memcmp(id, "GMSE01", 6) == 0)
	{
		gIni.version = SUSA_VER_US;
		codes = fastany_GMSE01;
		size = sizeof(fastany_GMSE01);
	}
	else if (memcmp(id, "GMSP01", 6) == 0)
	{
		gIni.version = SUSA_VER_PAL;
		codes = fastany_GMSP01;
		size = sizeof(fastany_GMSP01);
	}
	else if (memcmp(id, "GMSJ01", 6) == 0)
		ShowMessageScreenAndExit("Japanese 1.1 discs are not supported. Use JP 1.0, US or PAL.", 1);
	else
		ShowMessageScreenAndExit("Insert a Super Mario Sunshine disc (JP 1.0, US or PAL).", 1);

	/* Write the codes next to boot.dol, on the device the kernel reads. */
	char dir[200] = "/";
	const char *colon = strchr(launch_dir, ':');
	if (colon && colon[1] == '/' && strlen(colon + 1) < sizeof(dir))
		strcpy(dir, colon + 1);

	char path[256];
	snprintf(path, sizeof(path), "%s:%sfastany_%s.gct", GetRootDevice(), dir, id);
	gprintf("FastAny: writing %u bytes of codes to %s\r\n", size, path);

	FIL f;
	UINT wrote = 0;
	/* Leave the file alone if it already holds these codes. */
	if (f_open_char(&f, path, FA_READ) == FR_OK)
	{
		bool same = false;
		if (f_size(&f) == size)
		{
			u8 *old = malloc(size);
			if (old && f_read(&f, old, size, &wrote) == FR_OK && wrote == size)
				same = (memcmp(old, codes, size) == 0);
			free(old);
		}
		f_close(&f);
		if (same)
			goto codes_ready;
	}
	wrote = 0;
	if (f_open_char(&f, path, FA_WRITE | FA_CREATE_ALWAYS) != FR_OK)
		ShowMessageScreenAndExit("Could not write the Fast Any% codes to the SD/USB device.", 1);
	FRESULT res = f_write(&f, codes, size, &wrote);
	f_close(&f);
	if (res != FR_OK || wrote != size)
		ShowMessageScreenAndExit("Could not write the Fast Any% codes to the SD/USB device.", 1);

codes_ready:
	snprintf(ncfg->CheatPath, sizeof(ncfg->CheatPath), "%sfastany_%s.gct", dir, id);
	ncfg->Config |= NIN_CFG_CHEATS | NIN_CFG_CHEAT_PATH;
	ncfg->Config &= ~NIN_CFG_REMLIMIT;
	DCFlushRange((void*)ncfg, sizeof(NIN_CFG));
}
