#include "common.h"
/** Beam_UpdatePressorBeams @ 0x800EC2A4 (GAME.OVL) [confirmed]
 * Type 1 list (8011E518); kills when the key (*(+0xA8)&+0xAC) is released or in pause/cutscene and zeroes
 * 8005BF28/C0E8, otherwise sound 0x7E at random (1/8), length +0x94=+0x9C*6000/30 with +0x9C up to 30,
 * Fx_DrawAttachedGlow and 6 oscillating bytes +0xB4..0xB9 in +-10 with step +0xBA..0xBF.
 */

typedef struct V2 { s8 x; s8 y; } V2;
typedef struct Sub { s32 pad; V2 pos[3]; V2 vel[3]; } Sub;
typedef struct Owner {
    u8 pad0[0xFC];
    s32 flags;
} Owner;

typedef struct Beam {
    u8 pad0[8];
    s32 flags;
    u8 padC[8];
    Owner *owner;
    u8 pad18[0x94 - 0x18];
    s32 intensity;
    u8 pad98[4];
    s32 charge;
    u8 pad_A0[8];
    s32 *trigger;
    s32 mask;
    s32 padB0;
    s8 wob[6];
    s8 wobVel[6];
    u8 padC0[0xEC - 0xC0];
    struct Beam *next;
} Beam;

extern void Beam_Kill(Beam *);
extern void Fx_DrawAttachedGlow(Beam *);
extern void Snd_PlayAtPosition(void *, s32);
extern s16 D_80058DCE[];
extern s16 D_80058E14;
extern s16 D_80058E16;
extern s32 D_8005BF28;
extern s32 D_8005C0E8;
extern s16 D_8011C36C;
extern s32 g_RandomSeed;

void Beam_UpdatePressorBeams(Beam *b) {
    s32 mode;
    s32 hit;
    s32 pressed;
    s32 cur;
    s32 i;
    s32 flags;
    s32 limit = 30;
    s32 hi;
    s32 lo;
    Sub *w;

    mode = 0;
    if (D_80058DCE[0] != 0 || D_8011C36C != 0) {
        mode = 1;
    }
    if (b == 0) {
        D_8005BF28 = 0;
        D_8005C0E8 = 0;
        return;
    }
    do {
        hit = 0;
        b->flags |= 0x8000;
        if (mode != 0 && (b->owner->flags & 0x60000)) {
            hit = 1;
        } else {
            flags = b->owner->flags;
            if ((flags & 0x20000) && D_80058E14 != 0) {
                hit = 1;
            } else if ((flags & 0x40000) && D_80058E16 != 0) {
                hit = 1;
            }
        }
        cur = D_80058DCE[0];
        pressed = 0;
        if (cur != 0) {
            if (b->owner->flags & 0x60000) pressed = 1;
        }
        hit |= pressed;
        if (!(*b->trigger & b->mask)) goto kill;
        if (hit != 0) goto kill;
        if (cur != 0) goto kill;
        if (D_8011C36C != 0) goto kill;
        {
            g_RandomSeed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
            if ((g_RandomSeed & 7) == 0) {
                Snd_PlayAtPosition((u8 *)b->owner + 0x14, 0x7E);
            }
            b->intensity = (b->charge * 6000) / limit;
            Fx_DrawAttachedGlow(b);
            if (D_80058DCE[-1] == 0) {
                if (b->charge < limit) {
                    b->charge++;
                }
                w = (Sub *)&b->padB0;
                for (i = 0; i < 3; i++) {
                    w->pos[i].x += w->vel[i].x;
                    if (w->pos[i].x > 10) {
                        w->pos[i].x = 10;
                        w->vel[i].x = -w->vel[i].x;
                    }
                    if (w->pos[i].x < -10) {
                        w->pos[i].x = -10;
                        w->vel[i].x = -w->vel[i].x;
                    }
                    w->pos[i].y += w->vel[i].y;
                    if (w->pos[i].y > 10) {
                        w->pos[i].y = 10;
                        w->vel[i].y = -w->vel[i].y;
                    }
                    if (w->pos[i].y < -10) {
                        w->pos[i].y = -10;
                        w->vel[i].y = -w->vel[i].y;
                    }
                }
            }
        }
        goto next;
kill:
        {
            flags = b->owner->flags;
            if (flags & 0x20000) {
                D_8005BF28 = 0;
            } else if (flags & 0x40000) {
                D_8005C0E8 = 0;
            }
            Beam_Kill(b);
        }
next:
        b = b->next;
    } while (b != 0);
}
