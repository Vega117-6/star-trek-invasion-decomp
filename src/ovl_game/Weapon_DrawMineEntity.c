#include "common.h"
/** Weapon_DrawMineEntity @ 0x800B0288 (GAME.OVL) [confirmed]
 * Mine draw: Obj_DrawModel and, during detonation (+0x166==2), Fx_DrawGlowRing(pos, colour increasing with
 * +0xB8, 0x20, radius from +0x58*0x8C/100>>8); with +0x100&0x80000 calls the empty hook 800dd09c.
 */

void Fx_DrawGlowRing(void *, s32, s32, s32, s32); /* extern */
void Obj_DrawModel();                              /* extern */
void Weapon_EmptyHook(void *);                     /* extern */

void Weapon_DrawMineEntity(void *arg0) {
    u8 *obj;
    s32 timer;
    s32 level;
    s32 color;
    s32 ringA;
    s32 ringB;
    s32 scaledA;
    s32 scaledB;

    obj = arg0;
    Obj_DrawModel();
    if (obj[0x166] == 2) {
        timer = *(s32 *)(obj + 0x58);
        ringA = ((timer * 0x8C) / 100) >> 8;
        level = *(s32 *)(obj + 0xB8);
        ringB = ((timer * 0xE6) / 100) >> 8;
        if (level < 0x20) {
            scaledA = (level * 0x32) >> 5;
            scaledB = (level * 0x11) >> 5;
            color = scaledA + (scaledB << 8) + (scaledB << 0x10);
        } else {
            color = 0x111132;
        }
        Fx_DrawGlowRing(obj + 0x14, color, 0x20, ringA, ringB);
    }
    if (*(s32 *)(obj + 0x100) & 0x80000) {
        Weapon_EmptyHook(obj);
    }
}
