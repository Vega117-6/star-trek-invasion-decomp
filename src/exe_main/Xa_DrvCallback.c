/** Xa_DrvCallback @ 0x80041AD8 (SLUS_009.24) [confirmed]
 * Pointer to +0x10 of the ADPCM driver struct 0x8004FAA8: CdlGetlocL to check the channel, SetMode, CdlSetfilter
 * (0xD) with channel +0x10, ReadS (0x1B), Snd_SetCdVolume/Xa_SetCdMix; repeats or frees the request at the end
 * of the track.
 */
#include "common.h"

typedef struct Xa {
    u8 pad0[4];
    u8 mode;
    u8 pad1;
    u8 mix;
    u8 pad2;
    u16 volume;
    u8 pad3[6];
    u8 channel;
    u8 pad4[3];
    s32 next;
} Xa;

typedef struct Drv {
    u8 pad0[9];
    u8 state;
    u8 pad1[2];
    s32 next;
    Xa *xa;
} Drv;

extern s32 CdControlB();
extern s32 CdControl();
extern void CdControlF();
extern s32 Cd_FreeRequest();
extern void Cd_SetResult();
extern void Snd_SetCdVolume();
extern void Xa_SetCdMix();
extern void Xa_DrvStart();
extern u8 D_8004FAA9[];
extern volatile s32 D_80056C48;
extern volatile s32 D_80056C74;

s32 Xa_DrvCallback(Drv *drv, s32 ev, s32 arg2, s32 arg3) {
    u8 cmd[8];
    u8 res[8];
    Xa *xa;
    s32 r;
    Drv *d;

    xa = drv->xa;
    if (arg3 == 2) {
      if (ev == 1) {
        D_80056C74 = 0;
        r = CdControlB(0x10, 0, res);
        D_80056C74 = arg3;
        if (r != 0) {
            if (res[5] != xa->channel) {
                return 0;
            }
        }
        if (xa->mode != 1) {
            D_80056C48 = Cd_FreeRequest(drv);
            return 1;
        }
        d = drv;
        d->next = xa->next;
        goto start;
      }
    }
    if (ev != 2) {
        return 0;
    }
    if (arg3 == 1) {
        D_80056C74 = 0;
        CdControlB(0xE, D_8004FAA9, 0);
        cmd[0] = 1;
        cmd[1] = xa->channel;
        CdControlF(0xD, cmd);
        D_80056C74 = ev;
        if (CdControl(0x1B, 0, res) == 0) {
            Cd_SetResult(drv, res[0]);
            return 0;
        }
        Snd_SetCdVolume(xa->volume);
        Xa_SetCdMix(xa->mix);
        return 0;
    }
    if (arg3 != 3) {
        return 0;
    }
    if ((drv->state & 7) == 4) {
        D_80056C74 = 0;
        return 0;
    }
    d = drv;
start:
    Xa_DrvStart(d);
    return 0;
}
