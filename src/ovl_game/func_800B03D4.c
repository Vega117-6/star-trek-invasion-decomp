#include "common.h"
/** Fx_InitDirectionTables @ 0x800B03D4 (GAME.OVL) [confirmed]
 * Normalises 9 SVECTORs from 0x8006C8D4 and scales the components by 75/512. Writes +0x18 into the photon and
 * quantum torpedo configurations, selected from the table at 0x80116AEC. Proj_UpdateHoming transforms these
 * vectors to draw the glow segments.
 */

typedef struct { s16 v[36]; } Tbl;
extern Tbl D_8006C8D4;
extern s16 D_80116A44;
extern s16 D_80116AA4;
s32 Math_NormalizeVector(s32 *in, s32 *out);

void Fx_InitDirectionTables(void) {
    s32 v[3];
    Tbl src;
    s32 i;

    src = D_8006C8D4;
    for (i = 0; i < 0x48; i += 8) {
        s16 *s = (s16 *)((u8 *)&src + i);
        v[0] = s[0];
        v[1] = s[1];
        v[2] = s[2];
        Math_NormalizeVector(v, v);
        *(s16 *)((u8 *)&D_80116A44 + i) = (u32)(v[0] * 0x4B) >> 9;
        *(s16 *)((u8 *)&D_80116A44 + i + 2) = (u32)(v[1] * 0x4B) >> 9;
        *(s16 *)((u8 *)&D_80116A44 + i + 4) = (u32)(v[2] * 0x4B) >> 9;
        *(s16 *)((u8 *)&D_80116AA4 + i) = (u32)(v[0] * 0x4B) >> 9;
        *(s16 *)((u8 *)&D_80116AA4 + i + 2) = (u32)(v[1] * 0x4B) >> 9;
        *(s16 *)((u8 *)&D_80116AA4 + i + 4) = (u32)(v[2] * 0x4B) >> 9;
    }
}
