/** Obj_AttachToParent @ 0x800ACBA4 (GAME.OVL) [confirmed]
 * Sole caller Ai_OrderAttachToParent: update +0x48=Obj_UpdateFollowParent, parent +0x54, offset +0x58..+0x60 =
 * own position minus the parent's, flags 0x10000 and 0x80 of +0xfc cleared and restored into +0x68/+0x6c.
 */
#include "common.h"

void Obj_UpdateFollowParent(void);
typedef struct Follow {
    struct Obj *parent;
    s32 dx, dy, dz;
    s32 pad[2];
    s32 flag;
} Follow;
typedef struct Obj {
    u8 p0[0x14];
    s32 x, y, z;
    u8 p20[0x28];
    void (*update)(void);
    u8 p4C[8];
    Follow follow;
    u8 p70[0x8C];
    s32 flags;
} Obj;

void Obj_AttachToParent(Obj *obj, Obj *parent) {
    s32 flags;
    Follow *follow;

    obj->update = Obj_UpdateFollowParent;
    follow = &obj->follow;
    follow->parent = parent;
    follow->dx = obj->x - parent->x;
    follow->dy = obj->y - parent->y;
    follow->dz = obj->z - parent->z;
    flags = obj->flags;
    if (flags & 0x10000) {
        obj->flags = flags & 0xFFFEFFFF;
        *(s32 *)((u8 *)obj + 0x68) = 1;
    } else {
        *(s32 *)((u8 *)obj + 0x68) = 0;
    }
    if (obj->flags & 0x80) {
        obj->flags &= -0x81;
        follow->flag = 1;
    } else {
        follow->flag = 0;
    }
}
