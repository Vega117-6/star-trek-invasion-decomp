/** Ai_UpdateMoveTo @ 0x800A6268 (GAME.OVL) [confirmed]
 * Update of order 0 / 63: steers (Ai_SteerTowards) toward obj+0xAC, or Ai_MoveToWaypoint if obj+0x104&0x8000000;
 * slows down (obj+0x5C, ext+0x28 = obj+0x58>>2) within 0x8000; ends at distance <0x5DC (or 0x5DC..6000 if the
 * distance starts rising again): Ai_FinishOrder + Script_RaiseEventType4(object, ext+0x54) = arrival event.
 */
#include "common.h"

typedef struct Body {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    u8 pad30[0x10];
    s32 f40;
    s32 f44;
    u8 pad48[8];
    s32 f50;
    s32 f54;
} Body;

typedef struct Ship {
    Body *body;
    u8 pad04[0x10];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0x34];
    s32 lastDist;
    s32 f58;
    s32 f5C;
    u8 pad60[0x4C];
    u8 wp[0x58];
    s32 flags;
    u8 pad108[8];
    s16 v110;
    u8 pad112[4];
    s16 v116;
    u8 pad118[4];
    s16 v11C;
} Ship;

extern s32 D_8011B408;
extern s32 D_8011B40C;
extern s32 D_8011B410;
s32 Ai_MoveToWaypoint(Ship *s, void *wp);
void Ai_SteerTowards(Ship *s, void *wp, s32 a, s32 b, s32 c);
void Ai_MoveShip(Ship *s, s32 a);
void Ai_FinishOrder(Ship *s);
void Script_RaiseShipReached(s32 a, s32 b);

void Ai_UpdateMoveTo(Ship *s) {
    s32 done = 0;
    s32 reached = 0;
    void *wp;
    s32 saved;

    if (s->body->f28 != 0) {
        wp = s->wp;
        if (s->flags & 0x08000000) {
            reached = Ai_MoveToWaypoint(s, wp);
        } else {
            Ai_SteerTowards(s, wp, 0, 0, 0);
        }
        if (s->f5C != 0) {
            if (D_8011B408 <= 0x7FFF) {
                s->body->f28 = s->f58 >> 2;
            }
        }
        if (D_8011B408 < 0x5DC || (s->lastDist < D_8011B408 && D_8011B408 < 0x1770) || reached != 0) {
            if (s->f5C == 0) {
                done = 1;
            } else {
                s->body->f28 = 0;
                s->body->f40 = 0;
                s->body->f44 = 0;
            }
        } else {
            s->body->f40 = D_8011B40C;
            s->body->f44 = D_8011B410;
        }
        s->lastDist = D_8011B408;
    } else if (s->body->f2C == 0) {
        done = 1;
    }
    Ai_MoveShip(s, 0);
    if (s->flags & 0x08000000) {
        s->x -= (s->v110 * (s->body->f2C >> 8)) >> 12;
        s->y -= (s->v116 * (s->body->f2C >> 8)) >> 12;
        s->z -= (s->v11C * (s->body->f2C >> 8)) >> 12;
    }
    if (done != 0) {
        saved = s->body->f54;
        Ai_FinishOrder(s);
        Script_RaiseShipReached(s->body->f50, saved);
    }
}
