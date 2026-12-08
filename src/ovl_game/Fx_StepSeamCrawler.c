#include "common.h"
/** Fx_StepSeamCrawler @ 0x80085F4C (GAME.OVL) [confirmed]
 * Verified (previous note corrected): moves the cursor toward the target by (unit vector 4096 * 5 >> 9) = ~40
 * units per frame (not 5/512 of the distance), widens the current index width by 0xF (shorts array param_2) and
 * the accumulator [0xe]; below distance 0x3C writes the final width, advances index/target (wrap) and if the
 * target equals the start index [0xf] inverts direction [0x10]. Sole caller Debris_UpdateChunk (800883d4, state
 * 0)
 */

typedef struct SeamPath {
    s32 count;
    u16 *points;
} SeamPath;

typedef struct SeamCrawler {
    u16 pos[3];
    u16 target[3];
    SeamPath *path;
    u8 pad0[6];
    s16 indexA;
    s16 indexB;
    u16 counter;
    u16 trail;
    s16 stopIndex;
    s16 reverse;
} SeamCrawler;

extern void VectorNormalSS(s16 *in, s16 *out);
extern s32 Math_Sqrt(s32 v);

void Fx_StepSeamCrawler(SeamCrawler *c, u16 *buf) {
    s32 d[3];
    s16 dir[3];
    u16 *pt;
    s32 x, t;

    dir[0] = c->target[0] - c->pos[0];
    dir[1] = c->target[1] - c->pos[1];
    dir[2] = c->target[2] - c->pos[2];
    VectorNormalSS(dir, dir);
    t = dir[0];
    c->pos[0] += (t * 5) >> 9;
    c->pos[1] += (dir[1] * 5) >> 9;
    c->pos[2] += (dir[2] * 5) >> 9;
    buf[c->indexA] += 0xF;
    c->trail += 0xF;
    x = (s16)c->target[0];
    t = (s16)c->pos[0];
    x -= t;
    d[0] = x;
    d[1] = (s16)c->target[1] - (s16)c->pos[1];
    d[2] = (s16)c->target[2] - (s16)c->pos[2];
    if (Math_Sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]) < 0x3C) {
        if (c->indexB == c->stopIndex) {
            c->reverse ^= 1;
        }
        if (c->reverse == 0) {
            if (buf) {
                buf[c->indexA] = c->trail;
            }
            c->indexB++;
            if (c->indexB >= c->path->count) {
                c->indexB = 0;
            }
            c->indexA++;
            if (c->indexA >= c->path->count) {
                c->indexA = 0;
            }
        } else {
            if (buf) {
                buf[c->indexB] = c->trail;
            }
            c->indexB--;
            if (c->indexB < 0) {
                c->indexB = c->path->count - 1;
            }
            c->indexA--;
            if (c->indexA < 0) {
                c->indexA = c->path->count - 1;
            }
        }
        *(volatile u16 *)&c->counter = c->counter + 1;
        pt = (*(SeamPath *volatile *)&c->path)->points + c->indexB * 4;
        c->target[0] = pt[0];
        c->target[1] = pt[1];
        c->target[2] = pt[2];
        c->trail = 0;
    }
}
