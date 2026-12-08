#include "common.h"
/** Obj_DrawBlinkLights @ 0x800257EC (SLUS_009.24) [confirmed]
 * walks the list obj+0x154: projects the position (ApplyMatrixLV with obj+0x10C, + obj+0x14, minus the camera
 * DAT_80058C98+8) with RotTransPers; oscillates intensity (+0x1A, step +0x18) with a random delay; draws
 * Fx_DrawSparkleLines (colour 0x808080) and Fx_DrawGlowSprite of radius 250000/z clamped to 4..0x13; called from
 * Player_Update.
 */

typedef struct Light {
    u8 pad0[0xC];
    s32 color;
    struct Light *next;
    u16 delay;
    s16 timer;
    s16 rate;
    s16 phase;
    s16 maxPhase;
} Light;

typedef struct Camera {
    u8 pad0[8];
    s32 x, y, z;
} Camera;

typedef struct Object {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad1[0x10C - 0x20];
    u8 mat[0x154 - 0x10C];
    Light *lights;
} Object;

extern s16 D_80058DCC;
extern s32 D_8005B414[];
extern Camera *D_80058C98;
extern s32 D_8005695C;

void ApplyMatrixLV(void *mat, void *in, s32 *out);
void SetRotMatrix(void *mat);
void SetTransMatrix(void *mat);
s32 RotTransPers(s16 *in, void *sxy, void *p, s32 *flag);
void Fx_DrawSparkleLines(void *sxy, s32 depth, s32 size, s32 color);
void Fx_DrawGlowSprite(void *sxy, s32 depth, s32 size, s32 color);

void Obj_DrawBlinkLights(Object *self) {
    s32 sxy[2];
    s32 v[3];
    s16 sv[3];
    s32 p;
    s32 flag;
    Light *light;
    s32 shift;
    s32 depth;
    s32 size;
    s32 a, b, c;
    s32 bits;
    s32 *tr;
    void *mat;
    Camera *cam;
    s32 t2;
    

    if (*((u8 *)self + D_80058DCC + 0xA) != 0) {
        light = self->lights;
        if (light != 0) {
            tr = D_8005B414;
            mat = tr - 5;
            do {
                s16 t = light->timer;
                if (t != 0) {
                    light->timer = t - 1;
                } else {
                    ApplyMatrixLV(self->mat, light, v);
                    v[0] += self->x;
                    v[1] += self->y;
                    v[2] += self->z;
                    tr[0] = 0;
                    tr[1] = 0;
                    tr[2] = 0;
                    SetRotMatrix(mat);
                    SetTransMatrix(mat);
                    cam = D_80058C98;
                    b = v[1];
                    a = v[0] - cam->x;
                    v[0] = a;
                    b -= cam->y;
                    v[1] = b;
                    c = v[2];
                    shift = 0;
                    a = __builtin_abs(a);
                    b = __builtin_abs(b);
                    a |= b;
                    c -= cam->z;
                    t2 = c;
                    t2 = __builtin_abs(t2);
                    a |= t2;
                    bits = a >> 14;
                    v[2] = c;
                    while (bits != 0) {
                        bits >>= 1;
                        shift++;
                    }
                    sv[0] = v[0] >> shift;
                    sv[1] = v[1] >> shift;
                    sv[2] = v[2] >> shift;
                    depth = RotTransPers(sv, sxy, &p, &flag) << (shift + 2);
                    if (depth >= 0x1A && !(flag & 0xFFFF0000)) {
                        if (depth >= 0x1F5) {
                            depth -= 0xC8;
                        }
                        light->phase += light->rate;
                        if (light->rate < 0) {
                            light->phase += light->rate;
                        }
                        if (light->phase >= light->maxPhase) {
                            light->rate = -light->rate;
                        } else if (light->phase <= 0) {
                            s32 rate, random;
                            s32 seed = D_8005695C;
                            u16 delay = light->delay;
                            rate = light->rate;
                            light->phase = 0;
                            random = (-seed) >> 3;
                            seed <<= 5;
                            random ^= seed;
                            *(u32 *)&D_8005695C = random;
                            random &= 3;
                            delay += random;
                            rate = __builtin_abs(rate);
                            light->timer = delay;
                            light->rate = rate;
                        }
                        size = 0x3D090 / depth;
                        if (size >= 0x14) size = 0x13;
                        if (size < 4) size = 4;
                        size = (light->phase * size) >> 12;
                        Fx_DrawSparkleLines(sxy, depth, size, 0x808080);
                        Fx_DrawGlowSprite(sxy, depth, size, light->color);
                    }
                }
                light = light->next;
            } while (light != 0);
        }
    }
}
