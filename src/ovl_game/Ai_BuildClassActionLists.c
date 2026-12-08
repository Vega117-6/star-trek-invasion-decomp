#include "common.h"
/** Ai_BuildClassActionLists @ 0x800C12B4 (GAME.OVL) [confirmed]
 * For each ship type (stride 0x44, count 8011C2F8) sorts by decreasing damage (s16[0]+s16[1]) the weapons of the
 * type mask tipo+0x24: primary list (entry+8 == 0xFFFF) and secondary, each Mem_Alloc; table at 8011D8B0 (0xC
 * bytes per type: n primaries, n secondaries, ptr, ptr). Called by Mission_FixupPointers 80096D98, then
 * Weapon_SetupLoadout(2).
 */

typedef struct ClassEntry {
    u16 base;
    u16 extra;
    u8 pad4[4];
    u16 kind;
    u8 padA[0x2A];
} ClassEntry;

typedef struct ClassDef {
    u8 pad[0x24];
    u32 mask;
    u8 pad28[0x1C];
} ClassDef;

typedef struct ClassLists {
    u16 count1;
    u16 count2;
    void **list1;
    void **list2;
} ClassLists;

extern u16 D_8011C2F8;
extern ClassDef *g_ShipTypes;
extern ClassEntry *D_8011C308;
extern ClassLists *D_8011D8B0;

extern void *Mem_Alloc(u32 size);
extern void *memset_80042F00(void *dst, s32 value, u32 size);
extern void *memcpy(void *dst, void *src, u32 size);
extern void Weapon_SetupLoadout(s32 mode);

ClassLists *Ai_BuildClassActionLists(void) {
    ClassLists *lists;
    ClassLists *out;
    ClassDef *def;
    ClassEntry *table;
    ClassEntry *best;
    ClassEntry *e;
    void *tmp[2][16];
    u16 limit = 0xFFFF;
    u16 bestIdx = 0xFFFF;
    u16 i;
    u16 j;
    u32 mask;

    lists = Mem_Alloc(D_8011C2F8 * 12);
    memset_80042F00(lists, 0, D_8011C2F8 * 12);
    def = g_ShipTypes;
    out = lists;
    for (i = 0; i < D_8011C2F8; out++, i++, def++) {
        mask = def->mask;
        if (mask != 0) {
            table = D_8011C308;
        loop:
            best = 0;
            for (j = 0; j < 0x1F; j++) {
                do { do { if (!(mask & (1 << j))) goto next; } while (0); } while (0);
                {
                    e = &table[j];
                    if (best == 0 || e->base + e->extra > limit) {
                        do { do {
                        limit = e->base + e->extra;
                        best = e;
                        bestIdx = j;
                        } while (0); } while (0);
                    }
                }
            next:;
            }
            if (best->kind == 0xFFFF) {
                tmp[0][out->count1++] = best;
            } else {
                tmp[1][out->count2++] = best;
            }
            mask &= ~(1 << bestIdx);
            if (mask != 0) goto loop;
        }
        if (out->count1 != 0) {
            out->list1 = Mem_Alloc(out->count1 * 4);
            memcpy(out->list1, tmp[0], out->count1 * 4);
        }
        if (out->count2 != 0) {
            out->list2 = Mem_Alloc(out->count2 * 4);
            memcpy(out->list2, tmp[1], out->count2 * 4);
        }
    }
    D_8011D8B0 = lists;
    Weapon_SetupLoadout(2);
    return lists;
}
