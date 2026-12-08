#include "common.h"
/** Obj_DrawLightPoints @ 0x8001A960 (SLUS_009.24) [confirmed]
 * model light-point list at *(0x8005CA00+idx*100), 12 bytes (xyz shorts, +6 part index, +8 colour), count
 * 0x8005C9F2; rotates them with the part/object matrix, scales by obj+0xD, RotTransPers; if z is between 0x19
 * and 1<<(scale+15) and intensity (obj+0x150) is positive, draws Gfx_DrawStarCross(0xAAAAAA) and
 * Gfx_DrawSprite(0x8005B6D0).
 */

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 part;
    s32 color;
} LightPoint;

typedef struct {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[0xC];
    s32 attached;
    u8 pad24[0x18];
} PartDef;

typedef struct {
    u8 pad0[0x14];
    PartDef *parts;
    u8 pad18[0x2A];
    s16 lightCount;
    u8 pad44[0xC];
    LightPoint *lights;
    u8 pad54[0x10];
} ObjDef;

typedef struct {
    u8 pad0[0x10];
    u8 matrix[0x20];
    s32 x;
    s32 y;
    s32 z;
} PartInst;

typedef struct {
    u8 pad0[0xC];
    PartInst *inst;
} PartSlot;

typedef struct {
    u8 pad0[4];
    s16 state;
    s16 pad6;
} LightState;

typedef struct {
    u8 pad0[4];
    LightState *states;
} LightBlock;

typedef struct {
    u8 pad0[0xD];
    s8 scale;
    u8 padE[6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0xEC];
    u8 matrix[0x38];
    u8 *slots;
    u8 pad148[8];
    LightBlock *lightBlock;
    u8 pad154[0xC];
    s16 def;
} Obj;

typedef struct {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
} Camera;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVec;

extern ObjDef D_8005C9B0[];
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mtx;
extern Mtx D_8005B400;
extern Camera *D_80058C98;
extern s32 D_8005B6D0[];

void ApplyMatrix(void *m, void *v, void *r);
void ApplyMatrixLV(void *m, void *v, void *r);
void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
s32 RotTransPers(void *v, void *xy, void *p, void *flag);
void Gfx_DrawStarCross(void *xy, s32 z, s32 size, s32 color);
void Gfx_DrawSprite(void *spr, s32 x, s32 y, s32 size, s32 color, s32 z);

void Obj_DrawLightPoints(Obj *obj) {
    Vec pos;
    SVec sv;
    s16 xy[2];
    s32 p;
    s32 flag;
    ObjDef *def;
    PartDef *part;
    PartInst *inst;
    Camera *cam;
    s32 i;
    s32 state;
    s32 shift;
    s32 bits;
    s32 z;
    s32 size;
    s32 sh;
    s32 lim;
    s32 dx;
    s32 dy;
    s32 dz;

    if (obj->lightBlock == 0) {
        return;
    }
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    def = &D_8005C9B0[obj->def];
    for (i = 0; i < def->lightCount; i++) {
        state = obj->lightBlock->states[i].state;
        if (state == 0) {
            continue;
        }
        part = &def->parts[def->lights[i].part];
        if (part->attached != 0) {
            inst = *(PartInst **)(obj->slots + (def->lights[i].part << 4) + 4);
            ApplyMatrix(inst->matrix, &def->lights[i], &pos);
            pos.vx += inst->x;
            pos.vy += inst->y;
            pos.vz += inst->z;
            ApplyMatrixLV(obj->matrix, &pos, &pos);
        } else {
            pos.vx = def->lights[i].x;
            pos.vy = def->lights[i].y;
            pos.vz = def->lights[i].z;
            pos.vx += part->x;
            pos.vy += part->y;
            pos.vz += part->z;
            ApplyMatrixLV(obj->matrix, &pos, &pos);
        }
        if (obj->scale >= 0) {
            pos.vx <<= obj->scale;
            pos.vy <<= obj->scale;
            pos.vz <<= obj->scale;
        } else {
            pos.vx >>= -obj->scale;
            pos.vy >>= -obj->scale;
            pos.vz >>= -obj->scale;
        }
        pos.vx += obj->x;
        pos.vy += obj->y;
        pos.vz += obj->z;
        SetRotMatrix(&D_8005B400);
        SetTransMatrix(&D_8005B400);
        cam = D_80058C98;
        pos.vx -= cam->x;
        pos.vy -= cam->y;
        shift = 0;
        pos.vz -= cam->z;
        bits = (__builtin_abs(pos.vx) | __builtin_abs(pos.vy) | __builtin_abs(pos.vz)) >> 14;
        while (bits != 0) {
            bits >>= 1;
            shift++;
        }
        sv.vx = pos.vx >> shift;
        sv.vy = pos.vy >> shift;
        sv.vz = pos.vz >> shift;
        z = RotTransPers(&sv, xy, &p, &flag) << (shift + 2);
        sh = obj->scale;
        if (sh < 0) {
            sh = 0;
            bits = 0;
        }
        if (z < 0x1A) {
            continue;
        }
        if (flag & 0xFFFF0000) {
            continue;
        }
        lim = 1 << (sh + 15);
        if (z >= lim) {
            continue;
        }
        size = lim / z;
        lim = size - 7;
        size = lim + (state >> 8);
        if (size >= 8) {
            size = 7;
        }
        if (size <= 0) {
            continue;
        }
        Gfx_DrawStarCross(xy, z, size + 1, 0xAAAAAA);
        Gfx_DrawSprite(D_8005B6D0, xy[0], xy[1], size, def->lights[i].color, z);
    }
}
