/** Shield_UpdateDomeAndDrawHits @ 0x800ED690 (GAME.OVL) [confirmed]
 * With dome 8011e544 active it keeps list 2 objects and player 80115ed4 on their own side (flag +0x100 0x2000000
 * inside, 0x40000 outside; zeroes velocity +0x2c..+0x34/+0xac..+0xb4; pushes the player back with
 * Ship_ApplyImpactSpin and sparks; event 0x2f); in any case then 80118fb0+=0x40, calls 80113ae0 (hit drawing,
 * named Shield_DrawHits) and Shield_UpdateDomeFx; from Game_Main.
 */
#include "common.h"

typedef struct Parent { u8 pad[0x50]; s32 id; } Parent;
typedef struct Obj Obj;
struct Obj {
    Parent *parent;
    u8 pad0[8];
    s8 alive;
    u8 pad1[7];
    s32 pos[3];
    u8 pad2[0xC];
    s32 z1[3];
    u8 pad3[0x74];
    s32 ac;
    s32 b0;
    s32 b4;
    u8 pad4[0x40];
    s32 f8;
    u8 pad5[4];
    s32 flags;
    u8 pad6[0x34];
    Obj *next;
};

extern s16 D_80058DCC;
extern u8 *D_80058C98;
extern s32 D_80118FB0;
extern s32 D_8011E540;
extern s32 D_8011E544;
extern s32 D_8011E558;
extern s32 D_8011E55C;
extern s32 D_8011E560;
extern Obj *D_80115ED4;
void Fx_SpawnSparkBurst(s32 *pos, s32 a, s32 b, s32 c, s32 d);
void Math_NormalizeVector(s32 *in, s32 *out);
void Mission_PostShipEvent(s32 id, s32 ev, s32 a, s32 b, s32 c);
Obj *Obj_GetListHead(s32 kind);
void Player_CancelManeuvers(s32 a);
void Shield_DrawHits(s16 a, u8 *cam);
s32 Shield_TestPoint(s32 *pos, s32 r, s32 f);
void Shield_UpdateDomeFx(void);
void Ship_ApplyImpactSpin(Obj *o, s32 *at, s32 *dir);

void Shield_UpdateDomeAndDrawHits(void) {
    s32 d[3];
    s32 at[3];
    Obj *o;
    s32 flags;
    s32 r;
    s32 v;
    Obj *pl;
    Parent *pf;

    if (D_8011E544 != 0) {
        o = Obj_GetListHead(2);
        if (D_8011E540 != 0) {
            for (; o != 0; o = o->next) {
                if (o->alive != 0) {
                    r = Shield_TestPoint(o->pos, D_8011E544, 0);
                    flags = o->flags;
                    if (flags & 0x40000) {
                        if (r == 1) {
                            o->ac = 0;
                            goto zero;
                        }
                    } else if (flags & 0x2000000) {
                        if (r == 0) {
                            o->ac = 0;
zero:
                            o->z1[0] = 0;
                            o->b0 = 0;
                            o->z1[1] = 0;
                            o->b4 = 0;
                            o->z1[2] = 0;
                        }
                    } else {
                        v = flags | 0x2000000;
                        if (r == 1 || (v = flags | 0x40000, r == 0)) {
                            o->flags = v;
                        }
                    }
                }
            }
        } else {
            for (; o != 0; o = o->next) {
                o->flags &= 0xFDFBFFFF;
            }
        }
        r = Shield_TestPoint(D_80115ED4->pos, D_8011E544, D_80115ED4->f8);
        if (D_8011E540 != 0) {
            flags = D_80115ED4->flags;
            if (!(flags & 0x2040000)) {
                D_80115ED4->flags = flags | 0x40000;
            }
            if (r == 2) {
                goto case2;
            }
            if (r == 1) {
                if (!(D_80115ED4->flags & 0x2000000)) {
                    goto normal;
                }
            }
            if (r != 0) {
                goto deflt;
            }
            if (!(D_80115ED4->flags & 0x2000000)) {
                goto tail;
            }
case2:
            if (D_80115ED4->flags & 0x2000000) {
                d[0] = -D_8011E558;
                d[1] = -D_8011E55C;
                d[2] = -D_8011E560;
            } else {
normal:
                d[0] = D_8011E558;
                d[1] = D_8011E55C;
                d[2] = D_8011E560;
            }
            Math_NormalizeVector(d, d);
            at[0] = D_80115ED4->pos[0] - (d[0] >> 4);
            at[1] = D_80115ED4->pos[1] - (d[1] >> 4);
            at[2] = D_80115ED4->pos[2] - (d[2] >> 4);
            Ship_ApplyImpactSpin(D_80115ED4, at, d);
            Player_CancelManeuvers(0);
            Fx_SpawnSparkBurst(D_80115ED4->pos, 0xF, 0x80, 0x5050, 0xF);
deflt:
            if (D_80115ED4->flags & 0x2000000) {
                Mission_PostShipEvent(D_80115ED4->parent->id, 0x2F, 0, 0, 0);
            }
        } else if (r == 1) {
            pl = D_80115ED4;
            pf = pl->parent;
            pl->flags = (pl->flags | 0x2000000) & 0xFFFBFFFF;
            Mission_PostShipEvent(pf->id, 0x2F, 0, 0, 0);
        } else {
            D_80115ED4->flags = (D_80115ED4->flags & 0xFDFFFFFF) | 0x40000;
        }
    }
tail:
    D_80118FB0 += 0x40;
    Shield_DrawHits(D_80058DCC, D_80058C98 + 8);
    Shield_UpdateDomeFx();
}
