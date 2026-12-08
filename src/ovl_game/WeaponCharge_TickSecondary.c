#include "common.h"
/** WeaponCharge_TickSecondary @ 0x800B2104 (GAME.OVL) [confirmed]
 * Callback +0x20 of the chargeable secondary slots (Weapon_BuildSecondaryList, GRAVITIC/TRILITHIUM MINES,
 * PHOTONIC MISSILE, TORPEDO): like 0x800B21AC but divides by slot+0x1C.
 */

s32 Ship_GetHardpointPos(s32, s32 *, s32 *);
s32 WeaponCharge_Update(s32, s32 *, s32);
extern s16 D_80058DCC;
struct Ship { s32 pad[0x1C0/4]; };
extern s32 D_8005BF04[];
struct Cfg { s16 pad[10]; s16 div; };
void WeaponCharge_TickSecondary(s32 a, struct Cfg *c, s32 t) {
    s32 pos[3];
    s32 d;
    Ship_GetHardpointPos(a, *(s32 *)((u8 *)D_8005BF04 + D_80058DCC * 0x1C0), pos);
    d = (t << 12) / *(s16 *)((u8 *)c + 0x1C);
    WeaponCharge_Update(a, pos, d);
}
