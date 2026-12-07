/** WeaponCharge_TickPrimary @ 0x800B21AC (GAME.OVL) [confirmed]
 * Callback +0x18 of the chargeable primary slots (Weapon_BuildPrimaryList): Ship_GetHardpointPos(hardpoint
 * 0x8005BF04) and WeaponCharge_Update(ship, pos, (charge<<12)/slot+0x14); called by Player_UpdateWeapons when
 * counter +0x28 exceeds 10.
 */
#include "common.h"

s32 Ship_GetHardpointPos(s32, s32 *, s32 *);
s32 WeaponCharge_Update(s32, s32 *, s32);
extern s16 D_80058DCC;
struct Ship { s32 pad[0x1C0/4]; };
extern s32 D_8005BF04[];
struct Cfg { s16 pad[10]; s16 div; };
void WeaponCharge_TickPrimary(s32 a, struct Cfg *c, s32 t) {
    s32 pos[3];
    s32 d;
    Ship_GetHardpointPos(a, *(s32 *)((u8 *)D_8005BF04 + D_80058DCC * 0x1C0), pos);
    d = (t << 12) / *(s16 *)((u8 *)c + 0x14);
    WeaponCharge_Update(a, pos, d);
}
