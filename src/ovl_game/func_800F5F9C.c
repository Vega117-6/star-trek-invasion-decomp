#include "common.h"
/** Reticle_DrawLockTriangle @ 0x800F5F9C (GAME.OVL) [confirmed]
 * Computes with rsin/rcos (angle, angle+-0xF8, radius param_3/2, side 0xD) the 3 vertices around the center,
 * caches them (pointer 0x8011E7E0, ctx+0x88) and with +0x66==1 reuses them, and draws with Hud_DrawTriangleF3;
 * only caller Reticle_DrawCrosshair.
 */

typedef struct { s16 x; s16 y; } P2;
typedef struct { u8 pad[0x66]; u8 mode; u8 pad67[0xD]; s32 flag; } Ret;

s32 rsin(s32 a);
s32 rcos(s32 a);
void Hud_DrawTriangleF3(s32 a0, s16 a1, s16 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern P2 *volatile D_8011E7E0;

void Reticle_DrawLockTriangle(Ret *ret, P2 *off, s32 size, s32 ang, s32 arg4, s32 arg5) {
    P2 a;
    P2 b;
    P2 c;
    P2 q;
    s32 s4, s3, s2, s1, s0, v0;
    s32 t;

    if (ret->mode != 1) {
        s4 = rsin(ang);
        s3 = rcos(ang);
        s2 = rsin(ang - 0xF8);
        s1 = rcos(ang - 0xF8);
        s0 = rsin(ang + 0xF8);
        v0 = rcos(ang + 0xF8);
        q.x = 0;
        q.y = -size;
        t = (q.y >> 1) * s4;
        a.x = t >> 12;
        a.y = ((q.y >> 1) * s3) >> 13;
        q.y = -0xD;
        b.x = a.x + ((q.y * s2) >> 12);
        b.y = a.y + ((q.y * s1) >> 13);
        c.x = a.x + ((q.y * s0) >> 12);
        t = q.y * v0;
        c.y = a.y + (t >> 13);
        if (ret->flag == 0) {
            if (ang == 0) {
                b.x--;
                b.y++;
                c.x++;
                c.y++;
            } else {
                b.x++;
            }
        }
        *D_8011E7E0++ = a;
        *D_8011E7E0++ = b;
        *D_8011E7E0++ = c;
    } else {
        a = *D_8011E7E0++;
        b = *D_8011E7E0++;
        c = *D_8011E7E0++;
    }
    a.x += off->x;
    b.x += off->x;
    c.x += off->x;
    a.y += off->y;
    b.y += off->y;
    c.y += off->y;
    Hud_DrawTriangleF3(arg4, b.x, b.y, c.x - b.x, c.y - b.y, a.x - b.x, a.y - b.y, 1, arg5 * 16);
}
