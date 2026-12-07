/** Fx_UpdateAttachedSparkJets @ 0x80027744 (SLUS_009.24) [confirmed]
 * draw callback +0x40 (run by Obj_RenderAll per viewport): if the parent (+0x9C)[0] has +0xC==0, calls the
 * destructor; for each jet, at timer 0, picks a direction = Z axis of the parent's matrix (obj+0x10C, or
 * 0x8005BDC4/0x8005BF84 depending on flag +0xFC bits 0x20000/0x40000), rotated by a random +-0x200 (xorshift
 * 0x8005695C); for 10 frames emits Fx_AddSprite at parent position+0x14 plus direction*remaining*0x82 plus the
 * rotated offset (offset +4 if cam+0x98==1, otherwise constant 0,1000,2000 from 0x80017E14); initial size 0x1E
 * growing by 5; colour fading (accumulating shorts); emits no primitives of its own.
 */
#include "common.h"

typedef struct Body {
    u8 pad00[0xC];
    s8 dead;
    u8 pad0D[0x7];
    s32 pos[3];
    u8 pad20[0xDC];
    u32 flags;
    u8 pad100[0xC];
    s16 matrix[1];
} Body;
typedef struct Jet {
    s32 pos[3];
    s32 pad0C;
    s32 life;
    s32 timer;
    s16 size;
    s16 sizeStep;
    u16 color[3];
    u16 pad22;
} Jet;
typedef struct Jets {
    Body *body;
    s32 offset[3];
    s32 pad10;
    s32 pad14;
    s32 count;
    s32 pad1C;
    s32 maxDelay;
    u16 colorStep[3];
    s16 life;
    Jet jets[1];
} Jets;
typedef struct Obj {
    u8 pad[0x4C];
    void (*onDead)(struct Obj *);
    u8 pad50[0x4C];
    Jets *jets;
} Obj;
typedef struct Cam { u8 pad[0x98]; s16 mode; } Cam;

typedef struct V4 { s32 a[4]; } V4;
extern V4 D_80017E14;
extern s16 D_8005BDC4[];
extern s16 D_8005BF84[];
extern s32 D_8005695C;
extern Cam *D_80058C98;

extern void Math_SetIdentityMatrix(s16 *m);
extern void Math_RotateMatrixYXZ(s16 *m, s32 x, s32 y, s32 z);
extern void ApplyMatrixLV(s16 *m, s32 *in, s32 *out);
extern void ApplyTransposeMatrixLV(s16 *m, s32 *in, s32 *out);
extern void Fx_QueueGlowDisc(s32 *pos, s32 size, s32 color, s32 arg);
extern s32 Math_RandRange(s32 lo, s32 hi);

void Fx_UpdateAttachedSparkJets(Obj *obj) {
    s32 v10[4];
    s32 v20[4];
    s16 mat[16];
    V4 fwd;
    Jets *j;
    Body *body;
    s16 *m;
    Jet *jet;
    s32 i;
    s32 scale;
    s32 seed;
    s32 r;
    u32 flags;

    fwd = D_80017E14;
    j = obj->jets;
    body = j->body;
    if (body->dead == 0) {
        obj->onDead(obj);
        return;
    }
    flags = body->flags;
    if (flags & 0x20000) {
        m = D_8005BDC4;
    } else if (flags & 0x40000) {
        m = D_8005BF84;
    } else {
        m = body->matrix;
    }
    jet = j->jets;
    for (i = 0; i < j->count; jet++, i++) {
        if (jet->timer != 0) {
            if (--jet->timer <= 0) {
                jet->timer = 0;
                Math_SetIdentityMatrix(mat);
                r = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
                seed = ((-r) >> 3) ^ (r << 5);
                D_8005695C = seed;
                Math_RotateMatrixYXZ(mat, (r & 0x3FF) - 0x200, (seed & 0x3FF) - 0x200, 0);
                jet->pos[0] = m[2];
                jet->pos[1] = m[5];
                jet->pos[2] = m[8];
                ApplyMatrixLV(mat, jet->pos, jet->pos);
                ApplyTransposeMatrixLV(m, jet->pos, jet->pos);
                jet->size = 0x1E;
                jet->sizeStep = 5;
                jet->life = j->life;
                jet->color[2] = 0;
                jet->color[1] = 0;
                jet->color[0] = 0;
            }
        } else {
            scale = jet->life * 130;
            ApplyMatrixLV(m, jet->pos, v10);
            v10[0] = (v10[0] * scale) >> 12;
            v10[1] = (v10[1] * scale) >> 12;
            v10[2] = (v10[2] * scale) >> 12;
            v10[0] += j->body->pos[0];
            v10[1] += j->body->pos[1];
            v10[2] += j->body->pos[2];
            if (D_80058C98->mode != 1) {
                ApplyMatrixLV(m, fwd.a, v20);
            } else {
                ApplyMatrixLV(m, j->offset, v20);
            }
            v10[0] += v20[0];
            v10[1] += v20[1];
            v10[2] += v20[2];
            jet->color[0] += j->colorStep[0];
            jet->color[1] += j->colorStep[1];
            jet->color[2] += j->colorStep[2];
            Fx_QueueGlowDisc(v10, jet->size,
                (s8)(jet->color[0] >> 8) + ((s8)(jet->color[1] >> 8) << 8) + ((s8)(jet->color[2] >> 8) << 16), 0);
            jet->size += jet->sizeStep;
            if (--jet->life <= 0) {
                jet->timer = Math_RandRange(1, j->maxDelay);
            }
        }
    }
}
