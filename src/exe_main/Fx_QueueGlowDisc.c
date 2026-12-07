/** Fx_QueueGlowDisc @ 0x80033878 (SLUS_009.24) [confirmed]
 * Verified: if param_2 (size) != 0 and 0x80056B84 < 0x80059060, copies into 0x80056B80+n*0x18: +0..8 position (3
 * ints from param_1), +0xC=param_3 (centre colour), +0x10=param_4 (edge colour), +0x14=param_2 (size);
 * increments the count. Renamed: the element is a soft disc (Fx_DrawGlowDiscList), not a sprite. Callers:
 * Boss_UpdateEnergyNet, Carrier_Update, Fx_AddHardpointGlow, Fx_DrawAttachedGlowPair, Fx_DrawShockwave,
 * Proj_UpdateGlowingShots (GAME), and Fx_UpdateAttachedSparkJets (0x80027744).
 */
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} SVEC3;

typedef struct {
    SVEC3 pos;
    s32 size;
    s32 color;
    s32 intensity;
} GlowDisc;

s32 D_80056B84;
GlowDisc *D_80056B80;
extern s16 D_80059060;

void Fx_QueueGlowDisc(SVEC3 *pos, s32 intensity, s32 size, s32 color) {
    GlowDisc *disc;

    if (intensity != 0) {
        if (D_80056B84 < D_80059060) {
            disc = &D_80056B80[D_80056B84];
            disc->pos.vx = pos->vx;
            disc->pos.vy = pos->vy;
            disc->pos.vz = pos->vz;
            D_80056B84++;
            disc->intensity = intensity;
            disc->size = size;
            disc->color = color;
        }
    }
}
