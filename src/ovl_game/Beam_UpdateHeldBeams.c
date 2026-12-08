#include "common.h"
/** Beam_UpdateHeldBeams @ 0x800E9C28 (GAME.OVL) [confirmed]
 * Updates list type 2 (0x8011E51C): the beam dies (Beam_Kill) when the key bit *(+0xA8) & +0xAC is released, or
 * when paused/in cutscene, and the duration +0x9C is 0 (for players always 0; it only decrements with 0x80058DCC
 * == 0); extends +0x94 by +0xB4 up to +0xB0, sparks 0x800E7FFC, GT4 plus two G4 with 0x800E8EC8. Verified in
 * F044 (auto mode of the phaser lock-on mod).
 */

typedef struct V2 { s8 x; s8 y; } V2;
typedef struct Sub { s32 limit; s32 step; V2 pos[4]; V2 vel[4]; } Sub;
typedef struct Owner {
    u8 pad0[0xC];
    s8 alive;
    u8 pad0D[0xFC - 0xD];
    s32 flags;
} Owner;

typedef struct Beam {
    s32 active;
    s32 pad4;
    s32 flags;
    u8 pad0C[0x14 - 0xC];
    Owner *owner;
    u8 pad18[0x70 - 0x18];
    u8 start[0x10];
    u8 end[0x10];
    s32 glow;
    s32 pos;
    s32 pad98;
    s32 life;
    s32 padA0;
    s32 padA4;
    s32 *maskPtr;
    s32 mask;
    s32 limit;
    s32 step;
    s8 wob[8];
    s8 wobVel[8];
    s32 color;
    u8 padCC[0xEC - 0xCC];
    struct Beam *next;
} Beam;

extern void Beam_Kill(Beam *b);
extern s32 Beam_ProjectQuad(void *a, void *b, s32 w, s32 l, void *prim, void *out, s32 *depth, s32 *dist);
extern void Beam_SpawnSparks(void *a, void *b, s32 c);
extern void Fx_DrawGlowSprite(void *p, s32 d, s32 s, s32 c);
extern void Gfx_AddPrimByDepth(s32 d, void *p);
extern void SetPolyG4(void *p);
extern void SetPolyGT4(void *p);
extern u8 *D_80056B18;
extern s16 D_80058DCC;
extern s16 D_80058DCE[];
extern s16 D_80058E14;
extern s16 D_80058E16;
extern s16 D_8005BDB4;
extern s16 D_8005BF74;
extern s16 D_8005C370;
extern s32 D_80115ED8;
extern s16 D_8011C36C;
extern u16 D_8011DF00;
extern u16 D_8011DF02;
extern u16 D_8011DF04;
extern u16 D_8011DF06;
extern u16 D_8011DF08;
extern u16 D_8011DF0C;
extern Owner *D_80115ED4;

void Beam_UpdateHeldBeams(Beam *b) {
    s32 hold;
    s32 go;
    s32 i;
    s32 kill;
    s32 pause;
    s32 isP1;
    s32 isP2;
    s32 res;
    s32 flags;
    s32 depth;
    s32 dist;
    s32 pt[2];
    Owner *o;
    Sub *w;

    hold = 0;
    if (D_80058DCE[0] != 0 || D_8011C36C != 0) {
        do { do { do { hold = 1; } while (0); } while (0); } while (0);
    }
    for (; b != 0; b = b->next) {
        if (b->active == 0) continue;
        b->flags &= 0xFFFF7FFF;
        kill = 0;
        if (hold != 0 && (b->owner->flags & 0x60000)) {
            kill = 1;
        } else {
            flags = b->owner->flags;
            if ((flags & 0x20000) && D_80058E14 != 0) {
                kill = 1;
            } else if ((flags & 0x40000) && D_80058E16 != 0) {
                kill = 1;
            }
        }
        pause = 0;
        if (D_80058DCE[0] != 0) {
            if (b->owner->flags & 0x60000) pause = 1;
        }
        kill |= pause;
        o = b->owner;
        isP1 = 0;
        if (o == D_80115ED4) {
            isP1 = D_8005BDB4 == 3;
        }
        kill |= isP1;
        isP1 = 0;
        if (D_80058DCE[-2] == 2 && o == (Owner *)D_80115ED8) {
            isP1 = D_8005BF74 == 3;
        }
        kill |= isP1;
        if ((*b->maskPtr & b->mask) == 0) goto check;
        if (kill == 0) goto body;
check:
        if (b->life == 0) goto kill;
body:
        {
            w = (Sub *)&b->limit;
            if (D_80058DCC == 0) {
                if (b->life != 0) {
                    b->life--;
                }
                b->pos += b->step;
                if (b->limit < b->pos) {
                    b->pos = b->limit;
                }
                Beam_SpawnSparks(b->start, b->end, 0x4080F0);
                for (i = 0; i < 4; i++) {
                    w->pos[i].x += w->vel[i].x;
                    do {
                    if (w->pos[i].x > 10) {
                        w->pos[i].x = 10;
                        w->vel[i].x = -w->vel[i].x;
                    }
                    } while (0);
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
            res = Beam_ProjectQuad(b->start, b->end, 0xAFC8, 0x1D4C0, D_80056B18, pt, &depth, &dist);
            if (depth != 0) {
                b->flags |= 0x8000;
                *(s32 *)(D_80056B18 + 4) = 0x707070;
                *(s32 *)(D_80056B18 + 0x10) = 0x707070;
                *(s32 *)(D_80056B18 + 0x1C) = 0x707070;
                *(s32 *)(D_80056B18 + 0x28) = 0x707070;
                *(u16 *)(D_80056B18 + 0xE) = D_8011DF02;
                *(u16 *)(D_80056B18 + 0x1A) = D_8011DF06;
                *(u16 *)(D_80056B18 + 0xC) = D_8011DF00;
                *(u16 *)(D_80056B18 + 0x18) = D_8011DF04;
                *(u16 *)(D_80056B18 + 0x24) = D_8011DF08;
                *(u16 *)(D_80056B18 + 0x30) = D_8011DF0C;
                D_80056B18[0xC] += w->pos[0].x + 10;
                D_80056B18[0xD] += w->pos[0].y + 10;
                D_80056B18[0x18] += w->pos[1].x - 10;
                D_80056B18[0x19] += w->pos[1].y + 10;
                D_80056B18[0x24] += w->pos[2].x + 10;
                D_80056B18[0x25] += w->pos[2].y - 10;
                D_80056B18[0x30] += w->pos[3].x - 10;
                D_80056B18[0x31] += w->pos[3].y - 10;
                SetPolyGT4(D_80056B18);
                D_80056B18[7] |= 2;
                Gfx_AddPrimByDepth(depth, D_80056B18);
                *(s32 *)(D_80056B18 + 0x38) = 0;
                *(s32 *)(D_80056B18 + 0x40) = 0;
                *(s32 *)(D_80056B18 + 0x48) = b->color;
                *(s32 *)(D_80056B18 + 0x50) = b->color;
                SetPolyG4(D_80056B18 + 0x34);
                D_80056B18[0x3B] |= 2;
                Gfx_AddPrimByDepth(depth, D_80056B18 + 0x34);
                *(s32 *)(D_80056B18 + 0x5C) = 0;
                *(s32 *)(D_80056B18 + 0x64) = 0;
                *(s32 *)(D_80056B18 + 0x6C) = b->color;
                *(s32 *)(D_80056B18 + 0x74) = b->color;
                SetPolyG4(D_80056B18 + 0x58);
                D_80056B18[0x5F] |= 2;
                Gfx_AddPrimByDepth(depth, D_80056B18 + 0x58);
                D_80056B18 += 0x7C;
                if (b->glow != 0 && (res & 2)) {
                    s32 sz = (s32)((D_8005C370 << 16) / (u32)dist) * 0xC8 >> 16;
                    if (sz > 0x20) sz = 0x20;
                    do { do { Fx_DrawGlowSprite(pt, dist, sz, 0xFF8080); } while (0); } while (0);
                }
            }
        }
        continue;
kill:
        Beam_Kill(b);
    }
}
