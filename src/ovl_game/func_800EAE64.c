#include "common.h"
/** Beam_UpdateShipBeams @ 0x800EAE64 (GAME.OVL) [confirmed]
 * List type 4 (8011E524): scales +0xA0/+0xA4 (delays) and +0x9C (duration), kills at end of duration, dead owner
 * (+0xC==0) or pause/cutscene, sound 0x2E only if the owner is not a player; draws GT4 (flag 0x200) and two G4
 * with colors +0xC8, in the delay phase the charge quad with +0xCC, width +0xD4*40000>>12.
 */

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
    u8 pad94[0x9C - 0x94];
    s32 life;
    s32 charge;
    s32 delay;
    u8 padA8[0xC8 - 0xA8];
    s32 color;
    s32 chargeColor;
    u8 padD0[4];
    s32 scale;
    s32 soundId;
    s32 sound;
    u8 padE0[0xEC - 0xE0];
    struct Beam *next;
} Beam;

extern void Beam_Kill(Beam *b);
extern void Beam_EmptyHook(Beam *b);
extern s32 Beam_ProjectQuad(void *a, void *b, s32 w, s32 l, void *prim, void *out, s32 *depth, s32 *dist);
extern s32 Beam_ProjectChargeQuad(void *a, void *b, s32 w, s32 l, void *prim, void *out, s32 *depth, s32 *dist);
extern void Fx_DrawGlowSprite(void *p, s32 d, s32 s, s32 c);
extern void Gfx_AddPrimByDepth(s32 d, void *p);
extern s32 Snd_PlayAtPosition(void *p, s32 id);
extern void SetPolyG4(void *p);
extern void SetPolyGT4(void *p);
extern u8 *D_80056B18;
extern s16 D_80058DCE[];
extern s16 D_80058E14;
extern s16 D_80058E16;
extern s16 D_8005C370;
extern s16 D_8011C36C;
extern u16 D_8011DF00;
extern u16 D_8011DF02;
extern u16 D_8011DF04;
extern u16 D_8011DF06;
extern u16 D_8011DF08;
extern u16 D_8011DF0C;
extern s32 D_800569BC;

void Beam_UpdateShipBeams(Beam *b) {
    s32 hold;
    s32 kill;
    s32 pause;
    s32 res;
    s32 flags;
    s32 depth;
    s32 dist;
    s32 pt[2];
    s32 w;
    Owner *o;

    hold = 0;
    if (D_80058DCE[0] != 0 || D_8011C36C != 0) {
        hold = 1;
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
        if (D_80058DCE[-1] == 0) {
            if (b->charge > 0) {
                b->charge--;
            } else if (b->delay > 0) {
                b->delay--;
            } else if (b->life > 0) {
                b->life--;
            }
        }
        if (b->life == 0 || b->owner == 0 || b->owner->alive == 0) {
            Beam_Kill(b);
        } else if (kill) {
            Beam_Kill(b);
        } else if (b->charge != 0) {
            if (D_800569BC & 1) {
                w = (b->scale * 0x9C40) >> 16;
                Beam_ProjectChargeQuad(b->start, b->end, w, w * 3, D_80056B18, pt, &depth, &dist);
                if (depth != 0) {
                    b->flags |= 0x8000;
                    *(s32 *)(D_80056B18 + 0x38) = 0;
                    *(s32 *)(D_80056B18 + 0x40) = 0;
                    *(s32 *)(D_80056B18 + 0x48) = b->chargeColor;
                    *(s32 *)(D_80056B18 + 0x50) = b->chargeColor;
                    SetPolyG4(D_80056B18 + 0x34);
                    D_80056B18[0x3B] |= 2;
                    Gfx_AddPrimByDepth(depth, D_80056B18 + 0x34);
                    *(s32 *)(D_80056B18 + 0x5C) = 0;
                    *(s32 *)(D_80056B18 + 0x64) = 0;
                    *(s32 *)(D_80056B18 + 0x6C) = b->chargeColor;
                    *(s32 *)(D_80056B18 + 0x74) = b->chargeColor;
                    SetPolyG4(D_80056B18 + 0x58);
                    D_80056B18[0x5F] |= 2;
                    Gfx_AddPrimByDepth(depth, D_80056B18 + 0x58);
                    D_80056B18 += 0x7C;
                }
            }
        } else if (b->delay == 0) {
            if (!(b->owner->flags & 0x60000) && b->sound == 0) {
                b->sound = 0x2E;
                b->soundId = Snd_PlayAtPosition(b->start, 0x2E);
            }
            w = (b->scale * 0x9C40) >> 12;
            res = Beam_ProjectQuad(b->start, b->end, w, w * 3, D_80056B18, pt, &depth, &dist);
            if (depth != 0) {
                b->flags |= 0x8000;
                if (b->flags & 0x200) {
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
                    SetPolyGT4(D_80056B18);
                    D_80056B18[7] |= 2;
                    Gfx_AddPrimByDepth(depth, D_80056B18);
                }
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
                    s32 sz = (s32)(((u32)(D_8005C370 << 16) / (u32)dist) * 0xC8) >> 16;
                    if (sz > 0x20) sz = 0x20;
                    Fx_DrawGlowSprite(pt, dist, sz, 0xFF8080);
                }
                if (b->flags & 0x10) {
                    Beam_EmptyHook(b);
                }
            }
        }
    }
}
