/** Mission_UpdateDriftCurrent @ 0x8008E9C4 (GAME.OVL) [confirmed]
 * Per-frame callback (if +0x58!=0): for each live ship in set +0x54 with speed +0x2c below 30% of the type's max
 * speed (+0x10), adds the attenuated thrust (1-v/vmax) and turns (ratan2, max 2/frame) toward point +0x14; adds
 * full thrust to list-2 objects with +0x168==0x11.
 */
#include "common.h"

typedef struct Prop {
    u8 pad0[0x2C];
    s32 f2c;
    u8 pad30[0xC8 - 0x30];
    s16 idx;
} Prop;
typedef struct Obj {
    Prop *p;
    u8 pad4[8];
    s8 flag;
    u8 padD;
    u16 rx;
    u16 ry;
    u8 pad12[2];
    s32 pos[3];
    u8 pad20[0x54 - 0x20];
    s32 f54;
    s32 f58;
    u8 pad5c[0xAC - 0x5C];
    s32 vel[3];
    u8 padb8[0x10C - 0xB8];
    s32 mat[8];
    u8 pad12c[0x138 - 0x12C];
    struct Obj *next;
    u8 pad13c[0x168 - 0x13C];
    u8 kind;
} Obj;
typedef struct Ent {
    u8 pad[0x1C];
    Obj *o;
} Ent;
typedef struct Row {
    u8 pad[0x10];
    s32 f10;
    u8 pad14[0x44 - 0x14];
} Row;

extern Ent *D_80059AD8[];
extern Row *D_8011C2FC;

s32 Mission_CollectSetAlive(s32 set, Ent **out);
void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
s32 ratan2(s32 y, s32 x);
s32 Math_ClampAbs(s32 v, s32 lim);
Obj *Obj_GetListHead(s32 list);

void Mission_UpdateDriftCurrent(Obj *m)
{
    s32 i;
    s32 n;
    Ent *e;
    Obj *h;
    s32 d[3];
    s32 v[3];
    s32 yaw;
    s32 pitch;

    if (m->f58 != 0) {
        n = Mission_CollectSetAlive(m->f54, D_80059AD8);
        for (i = 0; i < n; i++) {
            Prop *p;
            s32 a;
            s32 b;
            e = D_80059AD8[i];
            if (e->o != 0 && e->o->flag != 0) {
                p = e->o->p;
                { Row *td = D_8011C2FC; td += p->idx; b = td->f10 * 30 / 100; }
                a = p->f2c;
                if (a < b) {
                    d[0] = m->vel[0] - m->vel[0] * a / b;
                    d[1] = m->vel[1] - m->vel[1] * a / b;
                    d[2] = m->vel[2] - m->vel[2] * a / b;
                    e->o->pos[0] += d[0];
                    e->o->pos[1] += d[1];
                    e->o->pos[2] += d[2];
                    v[0] = m->pos[0] - e->o->pos[0];
                    v[1] = m->pos[1] - e->o->pos[1];
                    v[2] = m->pos[2] - e->o->pos[2];
                    ApplyTransposeMatrixLV(e->o->mat, v, v);
                    yaw = ratan2(v[0], v[2]);
                    pitch = ratan2(-v[1], __builtin_abs(v[2]));
                    e->o->rx += Math_ClampAbs(yaw, 2);
                    e->o->ry += Math_ClampAbs(pitch, 2);
                }
            }
        }
        for (h = Obj_GetListHead(2); h != 0; h = h->next) {
            if (h->kind == 0x11) {
                h->pos[0] += m->vel[0];
                h->pos[1] += m->vel[1];
                h->pos[2] += m->vel[2];
            }
        }
    }
}
