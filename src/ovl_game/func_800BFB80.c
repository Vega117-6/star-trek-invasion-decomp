/** Ai_ChooseEvasion @ 0x800BFB80 (GAME.OVL) [confirmed]
 * Called by Ai_UpdateCombat state 0 (at 800BEA84, a jump the decompiler did not show) when the target is within
 * 25000: capitals -> Ai_StartEvade(.,2,1); others by rand&0x7F and distance (< 0x30D4): state ext+0x80 = 0xC
 * (brake), 0xD (slow down/turn), 6 (break-off), or Ai_StartGetBehind if the target is the player (1 time in 4,
 * only if 8011E164 == 0, i.e. outside turret mode) or Ai_StartEvade.
 */
#include "common.h"

typedef struct Ship { u8 pad0[0x28]; s32 f28; u8 pad2C[0x54]; s16 mode; } Ship;
typedef struct Obj { Ship *ship; u8 pad4[0xD4]; struct Obj *target; u8 padDC[0x20]; s32 flags; } Obj;
typedef struct Cam { u8 pad[4]; struct Obj *obj; } Cam;
extern s32 D_8005695C;
extern s32 D_8011B408;
extern Cam *D_80058C98;
extern s16 D_8011E164;
extern void Ai_StartEvade(Obj *, Obj *, s32, s32);
extern void Ai_StartGetBehind(Obj *, Obj *);

void Ai_ChooseEvasion(Obj *o) {
    Obj *t;
    s32 seed;
    s32 r;
    if (o->flags & 0x100000) {
        Ai_StartEvade(o, o->target, 2, 1);
        return;
    } else {
        t = o->target;
        seed = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        D_8005695C = seed;
        r = seed & 0x7F;
        if (t->ship->f28 != 0) {
            if (r < 0x20) {
                if (D_8011B408 < 0x30D4) {
                    o->ship->mode = 0xC;
                    return;
                }
            }
            if (r < 0x40 && D_8011B408 < 0x30D4) {
                if (o->target != D_80058C98->obj || (r & 3) || D_8011E164 != 0) {
                    o->ship->mode = 6;
                    return;
                }
                Ai_StartGetBehind(o, o->target);
                return;
            }
            if (r >= 0x64 || D_8011B408 >= 0x30D4) {
                o->ship->mode = 0xD;
                return;
            }
            Ai_StartEvade(o, o->target, 6, 1);
            return;
        } else {
            if (t == D_80058C98->obj && !(seed & 3) && D_8011E164 == 0) {
                Ai_StartGetBehind(o, t);
                return;
            }
            Ai_StartEvade(o, o->target, 6, 1);
        }
    }
}
