/** Hazard_CreatePropulsionField @ 0x800CA260 (GAME.OVL) [confirmed]
 * Obj_Create(0,pos,1) with update +0x48 = Hazard_UpdatePropulsionField 800CA3A0 and radius param_2 in +0x54,
 * then param_3 nodes of 0x20 bytes (Mem_Alloc) chained from +0x154 via +0x10, color +0xC = 0xC03030, random
 * position within +-radius; sole caller Script_Cmd_CreatePropulsionField (command 65, args 0x1964 and 45).
 */
#include "common.h"

/* Creates the propulsion field object and its chain of linked particles. */
void *Obj_Create(s32, s32, s32, s32, s32);
void *Mem_Alloc(s32);
s32 Math_RandRange(s32, s32);
void Math_SetIdentityMatrix(void *);
extern void Hazard_UpdatePropulsionField(void);

void Hazard_CreatePropulsionField(s32 *pos, s32 range, s32 count) {
    s32 unused[2];
    u8 *obj;
    u8 *part;
    u8 *prev;
    s32 i;
    s32 neg;

    prev = NULL;
    if (count != 0) {
        obj = Obj_Create(0, pos[0], pos[1], pos[2], 1);
        i = 0;
        *(void **)(obj + 0x48) = (void *)Hazard_UpdatePropulsionField;
        *(s32 *)(obj + 0x54) = range;
        Math_SetIdentityMatrix(obj + 0x10C);
        neg = -range;
        if (count > 0) {
            do {
                part = Mem_Alloc(0x20);
                if (i == 0) {
                    *(void **)(obj + 0x154) = part;
                } else {
                    *(void **)(prev + 0x10) = part;
                }
                prev = part;
                *(s32 *)(part + 0xC) = 0xC03030;
                *(s16 *)(part + 0x1C) = 0xE00;
                *(s32 *)(part + 0x10) = 0;
                *(s16 *)(part + 0x1A) = 0;
                *(s16 *)(part + 0x18) = 0x14A;
                *(s16 *)(part + 0x14) = Math_RandRange(0, 0x1E);
                *(s16 *)(part + 0x16) = Math_RandRange(0, 0x1E);
                *(s32 *)(part + 0x0) = Math_RandRange(neg, range);
                *(s32 *)(part + 0x4) = Math_RandRange(neg, range);
                *(s32 *)(part + 0x8) = Math_RandRange(neg, range);
                i++;
            } while (i < count);
        }
    }
}
