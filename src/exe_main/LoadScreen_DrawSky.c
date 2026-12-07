/** LoadScreen_DrawSky @ 0x800346A0 (SLUS_009.24) [confirmed]
 * Sets matrix 0x8005B400 with zero translation, Gte_TransformVertices of 0x161 vertices from 0x80056B88+0x1530
 * and Sky_DrawStrips with colours +0x90 and +0x1110 of the same block. No direct caller (indirect call or dead
 * code).
 */
#include "common.h"

extern s32 SetRotMatrix(s32 *);
extern s32 SetTransMatrix(s32 *);
extern s32 Gte_TransformVertices(s32, void *, u16 *, s32);
extern s32 Sky_DrawStrips(void *, u16 *, s32, s32);
extern s32 D_80056B3C;
s32 D_80056B88;
extern s32 D_80059AD8[];
extern u16 D_8005AB70[];
extern u16 D_8005AB72;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;

void LoadScreen_DrawSky(void) {
    s32 *state;
    s32 *temp_s0;
    void *verts;
    u16 *flags;

    state = D_8005B414;
    temp_s0 = state - 5;
    D_80056B3C = 0x956;
    state[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(temp_s0);
    SetTransMatrix(temp_s0);
    verts = D_80059AD8;
    Gte_TransformVertices(D_80056B88 + 0x1530, verts, flags = D_8005AB70, 0x161);
    flags[0] |= 0x1000;
    D_8005AB72 |= 0x1000;
    Sky_DrawStrips(verts, flags, D_80056B88 + 0x90, D_80056B88 + 0x1110);
}
