/** Xa_DrvSavePosition @ 0x800417E0 (SLUS_009.24) [confirmed]
 * Pointer to +0x18 of the ADPCM driver struct 0x8004FAA8: CdControlB(0x10 = CdlGetlocL) and copies the MSF
 * position into the request (+0xC..+0xE), or the initial one if it fails.
 */
#include "common.h"

typedef struct XaDrv {
    u8 pad[0xC];
    u8 pos[3];
    u8 pad2;
    u8 *saved;
} XaDrv;
extern s32 D_80056C74;
extern s32 CdControlB(s32 cmd, u8 *param, u8 *result);

void Xa_DrvSavePosition(XaDrv *drv) {
    u8 res[8];
    s32 saved;
    s32 ok;
    u8 *p;
    saved = D_80056C74;
    D_80056C74 = 0;
    ok = CdControlB(0x10, 0, res);
    D_80056C74 = saved;
    if (ok) {
        drv->pos[0] = res[0];
        drv->pos[1] = res[1];
        drv->pos[2] = res[2];
    } else {
        p = drv->saved;
        drv->pos[0] = p[0x14];
        drv->pos[1] = p[0x15];
        drv->pos[2] = p[0x16];
    }
}
