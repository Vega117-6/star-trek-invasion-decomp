#include "common.h"
/** Borg_InitAdaptation @ 0x8009D0A8 (GAME.OVL) [confirmed]
 * Allocates 0x80 bytes in 0x80058dc4 (32 states + 32 timers) and creates an update entity 0x8009d138 that prints
 * 'Borg Adapted to Weapon' / 'Recalibrated'.
 */

extern void *Mem_Alloc(s32); extern void *Obj_Create(s32,s32,s32,s32,s32); extern void func_8009D138(void);
typedef struct { s16 h[32]; } Borg;
extern Borg *D_80058DC4;
void Borg_InitAdaptation(void) {
    Borg *b; s16 *p; s32 i; u8 *o;
    D_80058DC4 = Mem_Alloc(0x80);
    b = D_80058DC4;
    for (i = 0x1F, p = &b->h[31]; i >= 0; i--, p--) *p = 0;
    b->h[11] = 3; b->h[19] = 3; b->h[20] = 3; b->h[22] = 3; b->h[23] = 3; b->h[24] = 3; b->h[25] = 3; b->h[28] = 3; b->h[29] = 3;
    o = Obj_Create(0, 0, 0, 0, 1);
    *(void **)(o + 0x48) = func_8009D138;
}
