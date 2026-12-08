#include "common.h"
/** MemCard_CheckSlot @ 0x80088F84 (FRONTEND.OVL) [confirmed]
 * MemCardInit once (0x800569B8), MemCardStart, MemCardExist and MemCardAccept on channel 0 with MemCardSync,
 * then directory scan; returns 1 if the file exists or, with param_1, if it was created
 */

void MemCardAccept(s32);
void MemCardExist(s32);
void MemCardInit(s32);
void MemCardStart(void);
s32 MemCardSync(s32, s32 *, s32 *);
void MemCard_BuildSaveHeader(void);
s32 MemCard_CreateSaveFile(void);
void MemCard_ScanDirectory(void);
void PadStartCom(void);
void PadStopCom(void);
extern s8 D_800569B8;
extern s32 D_800ABF18;
extern s32 D_800ABF20;
extern s32 D_800ABF34;
extern u8 Weapon_DropMineBehind[];

s32 MemCard_CheckSlot(s32 create) {
    s32 r;
    s32 *cmds;
    s32 *res;

    PadStopCom();
    if (D_800569B8 == 0) {
        MemCardInit(0);
        MemCardSync(0, &D_800ABF18, &D_800ABF34);
        D_800569B8 = 1;
        D_800ABF20 = 1;
    }
    MemCardStart();
    cmds = &D_800ABF18;
    res = &D_800ABF34;
    MemCardSync(0, cmds, res);
    if (D_800ABF34 == 3)
        D_800ABF20 = 1;
    PadStartCom();
    MemCard_BuildSaveHeader();
    MemCardExist(0);
    MemCardSync(0, cmds, res);
    r = D_800ABF34;
    if (r == 3)
        D_800ABF20 = 1;
    if (r == 1)
        return 0;
    MemCardAccept(0);
    MemCardSync(0, cmds, res);
    r = D_800ABF34;
    if (r == 3)
        D_800ABF20 = 1;
    if (r == 4)
        return 0;
    MemCard_ScanDirectory();
    if (*(s8 *)(Weapon_DropMineBehind + 0xCC) != 0)
        return 1;
    if (*(s32 *)(Weapon_DropMineBehind + 0xD0) == 0x1E000)
        return 0;
    if (create == 0)
        return 0;
    return MemCard_CreateSaveFile();
}
