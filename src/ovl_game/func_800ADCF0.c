/** Ship_ForceVisible @ 0x800ADCF0 (GAME.OVL) [confirmed]
 * Read: closes 0x20000 effects with +0x54<2 of the ship, restores +0x40 from +0x44 and clears 0x400010 from
 * +0xfc; caller Script_SetShipHidden.
 */
#include "common.h"

void *Obj_GetListHead(s32);

void Ship_ForceVisible(u8 *arg0) {
    u8 *obj;
    void (*handler)(void *);
    s32 flags;

    obj = Obj_GetListHead(1);
    if (obj != NULL) {
        do {
            if (*(s8 *)(obj + 0xC) != 0 && (*(s32 *)(obj + 0x100) & 0x20000) && (u32)*(s32 *)(obj + 0x54) < 2 && *(u8 **)(obj + 0xD0) == arg0) {
                handler = *(void (**)(void *))(obj + 0x4C);
                handler(obj);
            }
            obj = *(u8 **)(obj + 0x130);
        } while (obj != NULL);
    }
    if (*(s32 *)(arg0 + 0xFC) & 0x400010) {
        *(s32 *)(arg0 + 0x40) = *(s32 *)(arg0 + 0x44);
    }
    flags = *(s32 *)(arg0 + 0xFC);
    flags = flags & -0x11;
    *(s32 *)(arg0 + 0xFC) = flags & 0xFFBFFFFF;
}
