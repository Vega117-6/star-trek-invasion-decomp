/** Vram_FindFreeRect @ 0x8003C92C (SLUS_009.24) [confirmed]
 * Walks the free list by width (+0xC, from 0x80056C10) and by height (+0xE, from 0x80056C14) and picks the
 * smallest sufficient free rectangle. Only caller: Vram_Alloc.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void *D_80056C10;
void *D_80056C14;

void *Vram_FindFreeRect(s32 arg0, s32 arg1) {
    void *var_a3;
    void *var_a2;
    void *var_v0;
    s16 temp_t0;

    var_a3 = D_80056C10;
    while (FIELD(var_a3, s16, 0xC) < arg0) {
        var_a3 = FIELD(var_a3, void *, 0x10);
    }
    while (FIELD(var_a3, s16, 0xE) < arg1) {
        var_a3 = FIELD(var_a3, void *, 0x10);
    }
    if (FIELD(var_a3, void *, 0x10) == NULL) {
        return NULL;
    }
    if (FIELD(var_a3, s16, 0xE) == arg1) {
        return var_a3;
    }
    var_a2 = D_80056C14;
    while (FIELD(var_a2, s16, 0xE) < arg1) {
        var_a2 = FIELD(var_a2, void *, 0x18);
    }
    while (FIELD(var_a2, s16, 0xC) < arg0) {
        var_a2 = FIELD(var_a2, void *, 0x18);
    }
    temp_t0 = FIELD(var_a2, s16, 0xC);
    if (temp_t0 == arg0) {
        return var_a2;
    }
    if (var_a3 == var_a2) {
        return var_a2;
    }
    if ((FIELD(var_a3, s16, 0xC) + FIELD(var_a3, s16, 0xE)) < (temp_t0 + FIELD(var_a2, s16, 0xE))) {
        return var_a3;
    }
    return var_a2;
}
