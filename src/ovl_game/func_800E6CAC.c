/** Beam_CheckCollisions @ 0x800E6CAC (GAME.OVL) [confirmed]
 * For each active beam without flag +8&0x400 calls Beam_HitTestObjects with object list 1 (ships), then for list
 * 4 objects tests the segments of beams owned by 0x60000 (players) with Math_SegmentIntersectsBox (half-side
 * 3000) and destroys them with Proj_DestroyProxy; called from Collision_UpdateAll.
 */
#include "common.h"

typedef struct Beam Beam;
struct Beam {
    s32 active;
    s32 f4;
    s32 flags;
    s32 fC;
    s32 f10;
    void *owner;
    u8 pad18[0x48];
    s32 start[3];
    s32 pad6C;
    s32 end[3];
    u8 pad7C[0x18];
    s32 f94;
    s32 f98;
    u8 pad9C[0x54];
    Beam *prev;
    Beam *next;
};
typedef struct Obj Obj;
struct Obj {
    u8 pad0[0xC];
    s8 alive;
    u8 padD[7];
    s32 pos[3];
    u8 pad20[0xB0];
    void *shooter;
    u8 padD4[0x28];
    s32 flags;
    u8 pad100[0x38];
    Obj *next;
};
void Beam_HitTestObjects(Beam *, Obj *);
s32 Math_ClipSegmentToBox(s32 *, s32 *, s32 *);
Obj *Obj_GetListHead(s32);
void Proj_DestroyProxy(Obj *);
extern Beam *D_8011E464;

void Beam_CheckCollisions(void) {
    s32 p0[3];
    s32 p1[3];
    s32 ext[3];
    Beam *b;
    Obj *o;
    Obj *target;

    for (b = D_8011E464; b != 0; b = b->next) {
        if (b->active != 0 && !(b->flags & 0x400)) {
            Beam_HitTestObjects(b, Obj_GetListHead(1));
        } else {
            b->f98 = b->f94;
        }
    }
    for (o = Obj_GetListHead(4); o != 0; o = o->next) {
        if (o->alive == 0) {
            continue;
        }
        for (b = D_8011E464; b != 0; b = b->next) {
            if (b->active == 0) {
                continue;
            }
            target = b->owner;
            if (target == 0) {
                continue;
            }
            if (!(target->flags & 0x60000)) {
                continue;
            }
            if (o->shooter == target) {
                continue;
            }
            p0[0] = b->start[0] - o->pos[0];
            p0[1] = b->start[1] - o->pos[1];
            p0[2] = b->start[2] - o->pos[2];
            p1[0] = b->end[0] - o->pos[0];
            p1[1] = b->end[1] - o->pos[1];
            p1[2] = b->end[2] - o->pos[2];
            ext[0] = 3000;
            ext[1] = 3000;
            ext[2] = 3000;
            if (Math_ClipSegmentToBox(p0, p1, ext) == 0) {
                continue;
            }
            Proj_DestroyProxy(o);
            if (o->alive == 0) {
                return;
            }
        }
    }
}
