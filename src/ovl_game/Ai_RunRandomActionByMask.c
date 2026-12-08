#include "common.h"
/** Ai_RunRandomActionByMask @ 0x800C15A4 (GAME.OVL) [confirmed]
 * Collects the weapons (bits up to 31) present both in mask param_3 and in type+0x24 and with handler B
 * (Weapon_FindHandlerB), picks one at random with the LFSR 8005695C and runs it; returns 0 if none. With
 * obj+0x104&0x10 removes bits 0x120000 from the mask.
 */

typedef struct Slot { void (*fn)(void *, void *); } Slot;
typedef struct Weapons { u8 pad[0x24]; u32 mask; } Weapons;
typedef struct Ctx { u8 pad[0x104]; u32 flags; } Ctx;
extern u8 *D_8011C308;
extern s32 D_8005695C;
Slot *Weapon_FindAiSecondarySlot(u8 *w);
s32 Ai_RunRandomActionByMask(Ctx *ctx, Weapons *wp, u32 mask) {
    Slot *list[6];
    u16 i = 0;
    u16 count = 0;
    s32 seed;
    Slot *s;
    if (mask & wp->mask) {
        if (ctx->flags & 0x10) {
            mask &= 0xFFEDFFFF;
        }
        do {
            u32 bit = 1 << i;
            if (!(mask & bit)) goto next;
            if (!(wp->mask & bit)) goto next;
            s = Weapon_FindAiSecondarySlot(D_8011C308 + i * 52);
            if (s == 0) goto next;
            list[count++] = s;
next:
            i++;
        } while (i < 0x1F);
    }
    if (count != 0) {
        seed = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        s = list[(seed & 0x7FFFFFFF) % count];
        D_8005695C = seed;
        s->fn(ctx, s);
        return 1;
    }
    return 0;
}
