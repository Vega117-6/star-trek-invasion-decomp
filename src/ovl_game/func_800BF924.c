#include "common.h"
/** Ai_FireRandomWeapon @ 0x800BF924 (GAME.OVL) [confirmed]
 * Picks at random a weapon from the primary list of the type (8011D8B0 + type*0xC) and, if Weapon_FindHandlerA
 * does not find the handler, tries them all in order until one works, then calls it.
 */

typedef struct WeaponSlot { void (*fire)(void *ctx, void *self); } WeaponSlot;
typedef struct WeaponSet { u16 count; u16 pad; WeaponSlot **list; u32 pad2; } WeaponSet;
typedef struct AiShip { u8 pad[0xC8]; s16 setIndex; } AiShip;
typedef struct AiCtx { AiShip *ship; } AiCtx;
extern WeaponSet *D_8011D8B0;
extern s32 g_RandomSeed;
extern WeaponSlot *Weapon_FindAiPrimarySlot(void *w);
void Ai_FireRandomWeapon(AiCtx *ctx, WeaponSet *set) {
    WeaponSlot *slot;
    u16 i;
    s32 seed;
    if (set == 0) { set = &D_8011D8B0[ctx->ship->setIndex]; }
    if (set->count != 0) {
        s32 r;
        seed = g_RandomSeed;
        r = (-seed >> 3) ^ (seed << 5);
        g_RandomSeed = r;
        slot = Weapon_FindAiPrimarySlot(set->list[(r & 0x7FFFFFFF) % set->count]);
        if (slot != 0) { slot->fire(ctx, slot); } else {
for (i = 0; i < set->count; i++) {
                slot = Weapon_FindAiPrimarySlot(set->list[i]);
                if (slot != 0) { slot->fire(ctx, slot); break; }
            }
        }
    }
}
