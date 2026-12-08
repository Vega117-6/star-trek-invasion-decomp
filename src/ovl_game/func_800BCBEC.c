#include "common.h"
/** Collision_SegmentVsPartMesh @ 0x800BCBEC (GAME.OVL) [confirmed]
 * Brings the endpoints into g8011d860/g8011d890 in the part's space (scale byte +0xd, matrix +0x10c transposed,
 * part offset +8..+0x10 or +0x30..0x38), AABB test with the part's shape +0xc (half-size shorts +8..+0xc) plus
 * margin param_7, then Coll_SegmentVsBoxes (80036b78) on the single box or the list of sub-boxes (count at
 * +0x10, pointer at +0x14 of the shape); reports point g8011d7b8 and normal g8011d880 in world; param_8 with
 * ship type h shortens the segment by 1/16.
 */

typedef struct Vec3 { s32 x, y, z; } Vec3;

typedef struct MeshBox {
    s16 center[3];
    s16 pad6;
    s16 extent[3];
    s16 padE;
    s32 count;
    struct MeshBox *subs;
    u8 pad18[0x10];
} MeshBox;

typedef struct PartModel {
    u8 pad0[0xC];
    MeshBox *mesh;
} PartModel;

typedef struct Part {
    u8 pad0[8];
    s32 offset[3];
    u8 pad14[0xC];
    s32 attached;
    u8 pad24[0xC];
    PartModel *model;
} Part;

typedef struct Frame {
    u8 pad0[0x10];
    s16 mat[0x10];
    s32 pos[3];
} Frame;

typedef struct FrameRef {
    u8 pad0[4];
    Frame *frame;
} FrameRef;

typedef struct ObjType {
    u8 pad0[0xC];
    s8 kind;
} ObjType;

typedef struct ObjInfo {
    u8 pad0[0x1C];
    ObjType *type;
} ObjInfo;

typedef struct ObjOwner {
    u8 pad0[0x50];
    ObjInfo *info;
} ObjOwner;

typedef struct Obj {
    ObjOwner *owner;
    u8 pad4[9];
    s8 shift;
    u8 padE[6];
    s32 pos[3];
    u8 pad20[0xEC];
    s16 mat[0x10];
} Obj;

extern Vec3 D_8011D7B8;
extern s32 D_8011D83C;
extern Vec3 D_8011D860;
extern Vec3 D_8011D880;
extern Vec3 D_8011D890;

void ApplyMatrixLV(s16 *m, Vec3 *v, Vec3 *out);
void ApplyTransposeMatrixLV(s16 *m, Vec3 *v, Vec3 *out);
s32 Coll_SegmentVsFaces(MeshBox *box, Vec3 *a, Vec3 *b);

#define OUTSIDE(v, c, e) ((((v) - (c)) < 0 ? ((c) - (v)) : ((v) - (c))) > (e) + margin)
#define CAT2(a, b) a##b
#define CAT(a, b) CAT2(a, b)
#define TEST_OUT(v, c, e, label)                    \
    {                                               \
        s32 lim = (e) + margin;                     \
        s32 ctr = (c);                              \
        s32 val = (v);                              \
        if (val - ctr < 0) goto CAT(neg, __LINE__); \
        if (val - ctr <= lim) goto CAT(done, __LINE__); \
        goto label;                                 \
CAT(neg, __LINE__):                                 \
        if (ctr - val > lim) goto label;            \
CAT(done, __LINE__): ;                              \
    }
s32 Collision_SegmentVsPartMesh(s32 *p0, s32 *p1, Obj *obj, Part *part, FrameRef *ref,
                                s32 transform, s32 margin, s32 shrink) {
    MeshBox *mesh;
    MeshBox *sub;
    Frame *frame;
    s32 count;
    s32 i;
    s32 shrunk;
    s32 sh;

    sh = __builtin_abs(obj->shift);
    shrunk = 0;
    if (transform) {
        D_8011D860.x = p0[0] - obj->pos[0];
        D_8011D860.y = p0[1] - obj->pos[1];
        D_8011D860.z = p0[2] - obj->pos[2];
        D_8011D890.x = p1[0] - obj->pos[0];
        D_8011D890.y = p1[1] - obj->pos[1];
        D_8011D890.z = p1[2] - obj->pos[2];
        if (obj->shift >= 0) {
            D_8011D860.x = D_8011D860.x >> sh;
            D_8011D860.y = D_8011D860.y >> sh;
            D_8011D860.z = D_8011D860.z >> sh;
            D_8011D890.x = D_8011D890.x >> sh;
            D_8011D890.y = D_8011D890.y >> sh;
            D_8011D890.z = D_8011D890.z >> sh;
        } else {
            D_8011D860.x = D_8011D860.x << sh;
            D_8011D860.y = D_8011D860.y << sh;
            D_8011D860.z = D_8011D860.z << sh;
            D_8011D890.x = D_8011D890.x << sh;
            D_8011D890.y = D_8011D890.y << sh;
            D_8011D890.z = D_8011D890.z << sh;
        }
    } else {
        D_8011D860.x = p0[0];
        D_8011D860.y = p0[1];
        D_8011D860.z = p0[2];
        D_8011D890.x = p1[0];
        D_8011D890.y = p1[1];
        D_8011D890.z = p1[2];
    }
    if (part->attached) {
        frame = ref->frame;
        if (transform) {
            ApplyTransposeMatrixLV(obj->mat, &D_8011D860, &D_8011D860);
            ApplyTransposeMatrixLV(obj->mat, &D_8011D890, &D_8011D890);
        }
        if (!(D_8011D83C & 1)) {
            D_8011D860.x -= frame->pos[0];
            D_8011D860.y -= frame->pos[1];
            D_8011D860.z -= frame->pos[2];
            D_8011D890.x -= frame->pos[0];
            D_8011D890.y -= frame->pos[1];
            D_8011D890.z -= frame->pos[2];
        }
        ApplyTransposeMatrixLV(frame->mat, &D_8011D860, &D_8011D860);
        ApplyTransposeMatrixLV(frame->mat, &D_8011D890, &D_8011D890);
    } else {
        if (transform) {
            ApplyTransposeMatrixLV(obj->mat, &D_8011D860, &D_8011D860);
            ApplyTransposeMatrixLV(obj->mat, &D_8011D890, &D_8011D890);
        }
        if (!(D_8011D83C & 1)) {
            D_8011D860.x -= part->offset[0];
            D_8011D860.y -= part->offset[1];
            D_8011D860.z -= part->offset[2];
            D_8011D890.x -= part->offset[0];
            D_8011D890.y -= part->offset[1];
            D_8011D890.z -= part->offset[2];
        }
    }
    if (shrink && obj->owner && obj->owner->info && obj->owner->info->type->kind == 0x68) {
        shrunk = 1;
        D_8011D860.x -= D_8011D860.x >> 4;
        D_8011D860.y -= D_8011D860.y >> 4;
        D_8011D860.z -= D_8011D860.z >> 4;
        D_8011D890.x -= D_8011D890.x >> 4;
        D_8011D890.y -= D_8011D890.y >> 4;
        D_8011D890.z -= D_8011D890.z >> 4;
    }
    mesh = part->model->mesh;
    TEST_OUT(D_8011D860.x, mesh->center[0], mesh->extent[0], test_end);
    TEST_OUT(D_8011D860.y, mesh->center[1], mesh->extent[1], test_end);
    if (!OUTSIDE(D_8011D860.z, mesh->center[2], mesh->extent[2])) goto inside;
test_end:
    TEST_OUT(D_8011D890.x, mesh->center[0], mesh->extent[0], out);
    TEST_OUT(D_8011D890.y, mesh->center[1], mesh->extent[1], out);
    TEST_OUT(D_8011D890.z, mesh->center[2], mesh->extent[2], out);
    goto inside;
out:
    return 0;
inside:
    if (shrunk) {
        return 1;
    }
    count = mesh->count;
    if (count == 0) {
        if (Coll_SegmentVsFaces(mesh, &D_8011D860, &D_8011D890) == 0) {
            return 0;
        }
        if (part->attached) {
            if (!(D_8011D83C & 1)) {
                frame = ref->frame;
                ApplyMatrixLV(frame->mat, &D_8011D7B8, &D_8011D7B8);
                D_8011D7B8.x += frame->pos[0];
                D_8011D7B8.y += frame->pos[1];
                D_8011D7B8.z += frame->pos[2];
            }
            ApplyMatrixLV(obj->mat, &D_8011D7B8, &D_8011D7B8);
        } else {
            if (!(D_8011D83C & 1)) {
                D_8011D7B8.x += part->offset[0];
                D_8011D7B8.y += part->offset[1];
                D_8011D7B8.z += part->offset[2];
            }
            ApplyMatrixLV(obj->mat, &D_8011D7B8, &D_8011D7B8);
            ApplyMatrixLV(obj->mat, &D_8011D880, &D_8011D880);
        }
        if (obj->shift >= 0) {
            D_8011D7B8.x = D_8011D7B8.x << sh;
            D_8011D7B8.y = D_8011D7B8.y << sh;
            D_8011D7B8.z = D_8011D7B8.z << sh;
        } else {
            D_8011D7B8.x = D_8011D7B8.x >> sh;
            D_8011D7B8.y = D_8011D7B8.y >> sh;
            D_8011D7B8.z = D_8011D7B8.z >> sh;
        }
        D_8011D7B8.x += obj->pos[0];
        D_8011D7B8.y += obj->pos[1];
        D_8011D7B8.z += obj->pos[2];
        return 1;
    }
    mesh = mesh->subs;
    for (i = 0; i < count; mesh++, i++) {
        TEST_OUT(D_8011D860.x, mesh->center[0], mesh->extent[0], sub_end);
        TEST_OUT(D_8011D860.y, mesh->center[1], mesh->extent[1], sub_end);
        if (!OUTSIDE(D_8011D860.z, mesh->center[2], mesh->extent[2])) goto sub_inside;
sub_end:
        TEST_OUT(D_8011D890.x, mesh->center[0], mesh->extent[0], next);
        TEST_OUT(D_8011D890.y, mesh->center[1], mesh->extent[1], next);
        TEST_OUT(D_8011D890.z, mesh->center[2], mesh->extent[2], next);
sub_inside:
        if (Coll_SegmentVsFaces(mesh, &D_8011D860, &D_8011D890) == 0) {
            continue;
        }
        if (part->attached) {
            if (!(D_8011D83C & 1)) {
                frame = ref->frame;
                ApplyMatrixLV(frame->mat, &D_8011D7B8, &D_8011D7B8);
                D_8011D7B8.x += frame->pos[0];
                D_8011D7B8.y += frame->pos[1];
                D_8011D7B8.z += frame->pos[2];
            }
            ApplyMatrixLV(obj->mat, &D_8011D7B8, &D_8011D7B8);
        } else {
            if (!(D_8011D83C & 1)) {
                D_8011D7B8.x += part->offset[0];
                D_8011D7B8.y += part->offset[1];
                D_8011D7B8.z += part->offset[2];
            }
            ApplyMatrixLV(obj->mat, &D_8011D7B8, &D_8011D7B8);
            ApplyMatrixLV(obj->mat, &D_8011D880, &D_8011D880);
        }
        if (obj->shift >= 0) {
            D_8011D7B8.x = D_8011D7B8.x << sh;
            D_8011D7B8.y = D_8011D7B8.y << sh;
            D_8011D7B8.z = D_8011D7B8.z << sh;
        } else {
            D_8011D7B8.x = D_8011D7B8.x >> sh;
            D_8011D7B8.y = D_8011D7B8.y >> sh;
            D_8011D7B8.z = D_8011D7B8.z >> sh;
        }
        D_8011D7B8.x += obj->pos[0];
        D_8011D7B8.y += obj->pos[1];
        D_8011D7B8.z += obj->pos[2];
        return 1;
next:
        ;
    }
    return 0;
}
