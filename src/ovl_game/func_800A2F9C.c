/** Script_Cmd_Flash @ 0x800A2F9C (GAME.OVL) [confirmed]
 * Cmd 59, 4 args: position of object a0 (or of point 0x9c nearest to the ship a3); a1=0 Fx_SpawnWhiteFlash(pos,
 * a2), a1=1 Fx_SpawnExplosionAtPoint(pos, a2*0x32>>8, 0x808080). 101 uses in 18 DSMs (a1=1 x72, a2=255 x64).
 */
#include "common.h"

struct Pos3 { s32 x, y, z; };
struct Owner { u8 pad0[0x14]; s32 x, y, z; };
struct Src {
    u8 pad0[8]; s32 x, y, z;
    u8 pad1[8];
    struct Owner *owner;
};
struct Body { u8 pad0[0x10C]; u8 mtx[0x20]; };
struct BodyPos { u8 pad0[0x14]; s32 x, y, z; };
struct Part {
    struct BodyPos *body;
    u8 pad4[4];
    u8 vec[0x40];
    struct Part *next;
};
struct Holder { u8 pad0[0x9C]; struct Part *parts; };
struct Mid { struct Holder *holder; };
struct Target { u8 pad0[0x1C]; struct Mid *mid; };

void ApplyMatrixLV(void *m, void *in, void *out);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
void Fx_SpawnWhiteFlash(s32 *pos, s32 size);
void Fx_SpawnExplosionAtPoint(s32 *pos, u32 size, s32 color);

s32 Script_Cmd_Flash(void *ctx, s32 *args) {
    struct Src *src;
    s32 mode, size;
    struct Target *target;
    s32 p[3];
    s32 q[3];
    s32 best[3];
    s32 bestDist;
    s32 d;
    struct Part *part;
    struct Holder *h;
    struct Part *tmp;

    src = *(struct Src **)args;
    args++;
    mode = *args;
    args++;
    size = *args;
    target = *(struct Target **)(args + 1);
    if (src->owner != 0) {
        p[0] = src->owner->x;
        p[1] = src->owner->y;
        p[2] = src->owner->z;
    } else {
        p[0] = src->x;
        p[1] = src->y;
        p[2] = src->z;
    }
    if (target != (struct Target *)-1) {
        if (target->mid != 0) {
            h = target->mid->holder;
            if (h != 0) {
                tmp = h->parts;
                if (tmp != 0) {
                    part = tmp;
                    bestDist = 99999999;
                    do {
                        ApplyMatrixLV((u8 *)part->body + 0x10C, part->vec, q);
                        q[0] += part->body->x;
                        q[1] += part->body->y;
                        q[2] += part->body->z;
                        d = Math_ApproxDistance3(q[0] - p[0], q[1] - p[1], q[2] - p[2]);
                        if (d < bestDist) {
                            bestDist = d;
                            best[0] = q[0];
                            best[1] = q[1];
                            best[2] = q[2];
                        }
                        part = part->next;
                    } while (part != 0);
                    p[0] = best[0];
                    p[1] = best[1];
                    p[2] = best[2];
                }
            }
        }
    }
    switch (mode) {
    case 0:
        Fx_SpawnWhiteFlash(p, size);
        return 1;
    case 1:
        Fx_SpawnExplosionAtPoint(p, (u32)(size * 50) >> 8, 0x808080);
        return 1;
    default:
        return 1;
    }
}
