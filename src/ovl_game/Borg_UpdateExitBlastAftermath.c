#include "common.h"
/** Borg_UpdateExitBlastAftermath @ 0x801084CC (GAME.OVL) [confirmed]
 * Installed by Borg_UpdateEscapeBlastWave on exit. Every eighth frame out of seven calls
 * Borg_SpawnEscapeExplosion. When Obj+0xB8 expires (300 frames) calls the destructor and then the callback +0x50
 * of the exit tube model, at level+0x5C0.
 */

void Borg_SpawnEscapeExplosion(void *, s32);
extern u8 *D_80117144;
extern s32 g_FrameCounter;
typedef void (*Fn)(void *);
void Borg_UpdateExitBlastAftermath(u8 *obj) {
    u8 *o;
    if (g_FrameCounter & 7) {
        Borg_SpawnEscapeExplosion(obj, 1);
    }
    if (--*(s32 *)(obj + 0xB8) <= 0) {
        (*(Fn *)(obj + 0x4C))(obj);
        o = *(u8 **)(D_80117144 + 0x5C0);
        (*(Fn *)(o + 0x50))(o);
    }
}
