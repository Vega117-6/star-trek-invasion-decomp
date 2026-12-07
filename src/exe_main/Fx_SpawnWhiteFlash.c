/** Fx_SpawnWhiteFlash @ 0x80027B28 (SLUS_009.24) [confirmed]
 * Obj_Create at the given position with draw callback +0x40 = Fx_DrawBlastDiscs; state: +0x54=0 (intensity),
 * +0x58=0x7D (threshold), +0x5C=0xB (speed), phase +0x60=0, counter +0x62=0, scale +0x64 (param_2, e.g. 300 from
 * Ship_ExplodeSimple); and Fx_AddScreenFlash(0xFF,0xFF,0xFF); 6 callers (Ship_ExplodeSimple,
 * Ship_UpdateDelayedFlash, Weapon_DetonateTorpedo, Script_Cmd_Flash, Borg escape).
 */
#include "common.h"

struct Obj { u8 pad0[0x40]; void *draw; u8 pad1[0x10]; s32 f54; s32 f58; s32 f5C; s16 f60; s16 f62; s16 f64; };
struct Pos { s32 x; s32 y; s32 z; };
extern struct Obj *Obj_Create(s32, s32, s32, s32, s32);
extern void Fx_AddScreenFlash(s32, s32, s32);
extern void Fx_DrawBlastDiscs(void);
void Fx_SpawnWhiteFlash(struct Pos *pos, s32 arg1) {
    struct Obj *o;
    o = Obj_Create(0, pos->x, pos->y, pos->z, 1);
    o->draw = Fx_DrawBlastDiscs;
    o->f5C = 0xB;
    o->f54 = 0;
    o->f58 = 0x7D;
    o->f60 = 0;
    o->f62 = 0;
    o->f64 = arg1;
    Fx_AddScreenFlash(0xFF, 0xFF, 0xFF);
}
