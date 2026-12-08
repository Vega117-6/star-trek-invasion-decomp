#include "common.h"
/** Ship_FireRearHotspotSalvo @ 0x800C77CC (GAME.OVL) [confirmed]
 * Fires for each hotspot of type 2 (short +0x12 of the 20-byte record in 8005c9ec) a Projectile_SpawnTinted in
 * the radial direction (hotspot position rotated and normalized, NOT toward the player) with +0x8e/+0x90 x4 and
 * +0x89 x2; called by Ship_UpdateHotspotTurrets when the player is behind (local z<-999) every 64 frames; sound
 * 0x24.
 */

extern void ApplyMatrixLV(void *, s32 *, s32 *);
extern void Math_MatrixFromDirection(void *, s32 *);
extern u8 *Projectile_SpawnTorpedo(u8 *, u8 *, s32 *, s32 *, s32);
extern void Snd_Play(s32, s32);
extern void VectorNormal(s32 *, s32 *);
extern u8 D_8005C9B0[];
typedef struct { u8 *p; u8 pad[0x60]; } Ent;
extern Ent D_8005C9C4[];
extern u8 *D_80115ED4;

void Ship_FireRearHotspotSalvo(u8 *ship) {
    s32 pos[3];
    s32 dir[3];
    u8 *entry;
    s16 *hot;
    s16 *h2;
    u8 *part;
    u8 *proj;
    s32 i;
    s32 x;
    s32 y;
    s32 hx;

    entry = D_8005C9B0 + *(s16 *)(ship + 0x160) * 100;
    if (*(s8 *)(D_80115ED4 + 0xC) != 0) {
        hot = *(s16 **)(entry + 0x3C);
        for (i = 0; i < *(s16 *)(entry + 0x36); i++, hot += 10) {
            h2 = hot + 2;
            if (h2[7] == 2) {
                part = D_8005C9C4[*(s16 *)(ship + 0x160)].p + h2[6] * 60;
                hx = hot[0];
                x = (hx + *(s32 *)(part + 8)) << *(s8 *)(ship + 0xD);
                pos[0] = x;
                y = (h2[-1] + *(s32 *)(part + 0xC)) << *(s8 *)(ship + 0xD);
                pos[1] = y;
                pos[2] = (h2[0] + *(s32 *)(part + 0x10)) << *(s8 *)(ship + 0xD);
                dir[0] = x;
                dir[1] = y;
                dir[2] = 0;
                ApplyMatrixLV(ship + 0x10C, dir, dir);
                VectorNormal(dir, dir);
                proj = Projectile_SpawnTorpedo(ship, D_80115ED4, pos, dir, 1);
                if (proj != 0) {
                    Math_MatrixFromDirection(proj + 0x18, dir);
                    *(u16 *)(proj + 0x8E) <<= 2;
                    *(u16 *)(proj + 0x90) <<= 2;
                    *(u8 *)(proj + 0x89) <<= 1;
                }
            }
        }
        Snd_Play(0x24, 0xF);
    }
}
