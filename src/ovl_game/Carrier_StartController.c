#include "common.h"
/** Carrier_StartController @ 0x80111F10 (GAME.OVL) [confirmed]
 * Sole caller NamedObj_SetupImpact 800C84B4 (model IMPACT): creates the controller with Obj_Create(0,0,0,0,1),
 * Carrier_InitController(ship, ctrl, player ship), flag +0x100 |= 0x4000000, zeroes ext+8..+0x12 and
 * ext+0x18..+0x22 (color levels, not shields) and the tractor counter 8012118C.
 */

void Carrier_InitController(void *, void *, s32);
void *Obj_Create(s32, s32, s32, s32, s32);
extern s32 D_8012118C;
extern void *D_80058C98;

void Carrier_StartController(void *arg0) {
    void *ctrl;
    void *base;

    ctrl = Obj_Create(0, 0, 0, 0, 1);
    Carrier_InitController(arg0, ctrl, ((s32 *)D_80058C98)[1]);
    *(s32 *)((u8 *)arg0 + 0x100) |= 0x04000000;
    *(s16 *)((u8 *)*(void **)arg0 + 0x8) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0xA) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0xC) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0xE) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0x10) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0x12) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0x18) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0x1A) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0x1C) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0x1E) = 0;
    *(s16 *)((u8 *)*(void **)arg0 + 0x20) = 0;
    base = *(void **)arg0;
    D_8012118C = 0;
    *(s16 *)((u8 *)base + 0x22) = 0;
}
