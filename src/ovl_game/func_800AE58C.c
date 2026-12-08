#include "common.h"
/** Fx_SpawnSparkJet @ 0x800AE58C (GAME.OVL) [confirmed]
 * Verified: parameters (pos, dir, n, speed (0=1000), colour, fade, spread): speed =
 * Math_NormalizeVector(dir)*speed>>12 plus random noise (rand & (spread-1)) - spread/2 per axis, same special
 * colour codes -1..-4 and colour/fade decrement as Fx_SpawnSparkBurst; called by Proj_UpdateMissile (l.41:
 * n,100,0x5050,0x1E,0x20 for the trail) and 8 other callers.
 */

typedef struct Spark {
    s32 pos[3];
    s16 vel[3];
    u8 pad0[0xA];
    u8 color[3];
    u8 pad1[2];
    u8 fade[3];
} Spark;

typedef union SparkColor {
    s32 word;
    u8 ch[4];
} SparkColor;

extern s32 D_8005695C;
extern Spark *Fx_AllocSpark(void);
extern void Math_NormalizeVector(s32 *in, s32 *out);

#define SPARK_RAND() (D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5))

void Fx_SpawnSparkJet(s32 *pos, s32 *dir, s32 count, s32 speed, s32 mode, s32 divisor, s32 spread) {
    s32 vel[3];
    u8 cb[4];
    s32 word;
    s32 i;
    s32 c0, c1, c2;
    s32 f0, f1, f2;
    Spark *spark;

    if (speed == 0) {
        speed = 1000;
    }
    Math_NormalizeVector(dir, vel);
    vel[0] = (vel[0] * speed) >> 12;
    vel[1] = (vel[1] * speed) >> 12;
    vel[2] = (vel[2] * speed) >> 12;
    for (i = 0; i < count; i++) {
        if (mode >= 0) {
            word = mode;
        } else {
            switch (mode) {
            case -1:
                *(s32 *)cb = 0x8080;
                cb[0] += SPARK_RAND() & 0x7F;
                break;
            case -2:
                *(s32 *)cb = 0x808000;
                cb[2] += SPARK_RAND() & 0x7F;
                break;
            case -3:
                *(s32 *)cb = 0x8080;
                cb[1] += SPARK_RAND() & 0x7F;
                break;
            case -4:
                *(s32 *)cb = 0x808080;
                SPARK_RAND();
                cb[0] += D_8005695C & 0x7F;
                cb[1] += D_8005695C & 0x7F;
                cb[2] += D_8005695C & 0x7F;
                break;
            }
            word = *(s32 *)cb;
        }
        c0 = word & 0xFF;
        c1 = (word >> 8) & 0xFF;
        c2 = (word >> 16) & 0xFF;
        f0 = c0 / divisor;
        f1 = c1 / divisor;
        f2 = c2 / divisor;
        spark = Fx_AllocSpark();
        spark->pos[0] = pos[0];
        spark->pos[1] = pos[1];
        spark->pos[2] = pos[2];
        spark->vel[0] = vel[0] + ((SPARK_RAND() & (spread - 1)) - (spread >> 1));
        spark->vel[1] = vel[1] + ((SPARK_RAND() & (spread - 1)) - (spread >> 1));
        spark->vel[2] = vel[2] + ((SPARK_RAND() & (spread - 1)) - (spread >> 1));
        spark->color[0] = c0;
        spark->color[1] = c1;
        spark->color[2] = c2;
        spark->fade[0] = f0;
        spark->fade[1] = f1;
        spark->fade[2] = f2;
        if (c0 != 0 && spark->fade[0] == 0) {
            spark->fade[0] = 1;
        }
        if (c1 != 0 && spark->fade[1] == 0) {
            spark->fade[1] = 1;
        }
        if (c2 != 0 && spark->fade[2] == 0) {
            spark->fade[2] = 1;
        }
    }
}
