#include "common.h"
/** Ai_InitPathFollow @ 0x80080630 (GAME.OVL) [confirmed]
 * If Ai_IsOrderTargetAlive: allocates ext+0x7C (0xF4), obj+0x60 = type+0x10*param_4/100 (path speed), obj+0x54 =
 * first marker (Path_FindNextMarker), flag +0x64, state +0x65 = param_6, obj+0x68 = order, turn limits from
 * type+0x18/0x1A, Path_InitSegment, ext+0x54 = node. Returns obj or 0.
 */

typedef struct {
    u8 pad0[0x28];
    s32 field28;
    u8 pad2C[0x10];
    s32 field3C;
    u8 pad40[0x8];
    s32 field48;
    u8 pad4C[0x8];
    s32 path;
    u8 pad58[0x24];
    s32 segment;
    u8 pad7C2[0x48];
    s16 typeIndex;
} PathModel;

typedef struct {
    PathModel *model;
    u8 pad4[0x50];
    s32 node;
    u8 flag58;
    u8 pad59[2];
    u8 flag5B;
    u8 pad5C[4];
    s32 speed;
    u8 flags;
    u8 mode;
    u8 flag66;
    u8 pad67;
    s32 owner;
    u8 vec[0xC];
    u16 turnA;
    u16 turnB;
    u8 pad7C[0x30];
    s32 fieldAC;
    s32 fieldB0;
    s16 fieldB4;
    s16 fieldB6;
    s16 fieldB8;
    s16 fieldBA;
    u8 padBC[0x44];
    s32 flags100;
    u8 pad104[8];
    u8 matrix[1];
} PathState;

typedef struct {
    u8 pad[0x1C];
    PathState *state;
} Obj;

typedef struct {
    u8 pad0[0x10];
    s32 baseSpeed;
    u8 pad14[4];
    u16 turnA;
    u16 turnB;
} ShipType;

extern ShipType *D_8011C2FC;
extern s32 D_80116148;

s32 Ai_IsPlacedObjectAlive();
s32 Mem_Alloc(s32);
s32 Path_FindNextMarker(s32, s32, s32, s32);
s32 Path_IsAttackPathRecord(s32);
void Vec3_Zero(void *);
void Path_InitSegment(s32, s32);
void Math_OrthonormalizeMatrix(void *);

PathState *Ai_InitPathFollow(Obj *obj, s32 owner, s32 path, s32 percent, u8 loop, u8 mode) {
    PathState *st;
    ShipType *type;
    s32 *q;
    u16 tb;

    st = 0;
    if (Ai_IsPlacedObjectAlive() != 0) {
        st = obj->state;
        if (st->model->segment == 0) {
            st->model->segment = Mem_Alloc(0xF4);
        }
        st->flags &= 0xF0;
        type = (ShipType *)((u8 *)D_8011C2FC + st->model->typeIndex * 0x44);
        st->speed = type->baseSpeed * percent / 100;
        st->flag66 = 0;
        q = &st->node;
        st->node = Path_FindNextMarker(path, 0, 1, 0);
        st->flag58 = 0;
        st->flag5B = 0;
        if (loop) {
            st->flags |= 1;
        }
        if (Path_IsAttackPathRecord(path) & 0xFF) {
            st->flags |= 8;
        }
        st->mode = mode;
        st->owner = owner;
        st->turnA = type->turnA;
        tb = type->turnB;
        st->fieldB8 = 0;
        st->fieldBA = 0;
        st->fieldAC = -1;
        st->fieldB0 = D_80116148;
        st->turnB = tb;
        Vec3_Zero(st->vec);
        Path_InitSegment(st->model->segment, path);
        st->model->path = path;
        if (loop == 0) {
            st->flags |= 2;
            goto set_speed;
        }
        if (mode != 2) {
set_speed:
            st->model->field28 = q[3];
        } else {
            st->model->field28 = 0;
            st->flag66 = 0;
        }
        *(s16 *)((u8 *)q + 0x60) = 0;
        *((u8 *)q + 0x13) = 0;
        *((u8 *)q + 0x62) = 0;
        st->model->field48 = 0;
        st->model->field3C = 0;
        st->flags100 |= 8;
        Math_OrthonormalizeMatrix(st->matrix);
    }
    return st;
}
