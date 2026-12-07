/** Res_Load @ 0x80040FB8 (SLUS_009.24) [confirmed]
 * Res_Load(index, dest, alloc_top): if dest=0 allocates (byte+0x7FF)&~0x7FF with Mem_Alloc (Mem_AllocTop if
 * alloc_top!=0), reads with Cd_ReadStart and waits for Cd_ReadStatus==2; main uses it to load the overlays at
 * 0x8006C268. TOC entry from Res_GetEntry: pointer to the table at 0x8004FA74, 8 bytes per index; names at
 * 0x8004E8D0. Entry filter of the package invasion.mission-override (F053).
 */
#include "common.h"

extern s32 Cd_ReadStart(s32, s32, s32, s32);
extern s32 Cd_ReadStatus(s32);
extern s32 Mem_Alloc(s32);
extern s32 Mem_AllocTop(s32);
extern s32 *Res_GetEntry(void *);

s32 Res_Load(void *arg0, s32 arg1, s32 arg2) {
    s32 *entry;
    s32 buf;
    s32 size;
    s32 id;

    entry = Res_GetEntry(arg0);
    if (arg1 != 0) {
        buf = arg1;
    } else {
        size = (entry[1] + 0x7FF) & ~0x7FF;
        if (arg2 != 0) {
            buf = Mem_AllocTop(size);
        } else {
            buf = Mem_Alloc(size);
        }
        if (buf == 0) {
            return 0;
        }
    }
    do {
        id = Cd_ReadStart(entry[0], entry[1], buf, 1);
    } while (id == 0);
    do {
    } while (Cd_ReadStatus(id) != 2);
    return buf;
}
