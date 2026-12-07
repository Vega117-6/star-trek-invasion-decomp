/** Res_Init @ 0x80040EBC (SLUS_009.24) [confirmed]
 * Opens STARTREK.RES (CdSearchFile), reads 0x1048 bytes of TOC = 0x209 (521) entries, converts relative sectors
 * to absolute.
 */
#include "common.h"

/* Loads the resource block from CD and fixes up the offsets of the 0x1048 bytes read. */
extern s32 *Mem_AllocTop(s32);
extern s32 Cd_RegisterDriver(void *);
extern s32 sprintf(char *, char *, char *, char *);
extern s32 Cd_CancelAllAndWait(void);
extern s32 CdSearchFile(void *, char *);
extern s32 Cd_CallIdleHook(void);
extern s32 CdPosToInt(void *);
extern s32 Cd_ReadStart(s32, s32, s32 *, s32);
extern s32 Cd_ReadStatus(s32);

extern u8 D_8004FA88[];
extern s32 *D_8004FA74[];
extern s32 D_8004FA78;
extern s32 D_8004FA7C[];
extern char D_8004E8C0[];
extern char D_80056950[];
s32 D_80056AB4 = 0;

s32 Res_Init(void) {
    char cdLoc[0x18];
    char path[0x40];
    s32 pad[16];
    s32 *p;
    s32 *end;

    D_8004FA74[0] = Mem_AllocTop(0x1800);
    Cd_RegisterDriver(D_8004FA88);
    sprintf(path, (char *)&D_80056AB4, D_80056950, D_8004E8C0);
    Cd_CancelAllAndWait();
    CdSearchFile(cdLoc, path);
    Cd_CallIdleHook();
    D_8004FA78 = CdPosToInt(cdLoc);
    Cd_ReadStart(D_8004FA78, 0x1048, D_8004FA74[0], 0);
    do {
    } while (Cd_ReadStatus(0) != 2);
    p = D_8004FA74[0];
    end = (s32 *)((u8 *)p + 0x1048);
    D_8004FA7C[0] = 0x209;
    if (p != end) {
        do {
            *p += *(&D_8004FA7C[0] - 1);
            p += 2;
        } while (p != end);
    }
    return 1;
}
