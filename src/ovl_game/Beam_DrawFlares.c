#include "common.h"
/** Beam_DrawFlares @ 0x800EB7D0 (GAME.OVL) [confirmed]
 * For each active node: impact glow at the end +0x80 if +0x90 and zero delays, muzzle glow at +0x70 if flag 1
 * and type (+0xC) != 3, trail Fx_DrawScreenLineQuad with colors +0xC8/+0xD0 tag 0x2E, and 4 pulses along the
 * beam (phases 80118948) if flag 0x60 and 0x8000; only caller Beam_UpdateAll.
 */

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

#define ABS(x) __builtin_abs(x)

typedef struct Cam {
    u8 pad0[8];
    s32 x, y, z;
} Cam;

typedef struct Beam {
    u8 pad0[8];
    s32 flags;
    s32 type;
    u8 pad10[4];
    s32 owner;
    u8 pad18[0x70 - 0x18];
    s32 sx, sy, sz;
    u8 pad7C[4];
    s32 ex, ey, ez;
    u8 pad8C[4];
    s32 active;
    u8 pad94[0xA0 - 0x94];
    s32 hiddenA;
    s32 hiddenB;
    u8 padA8[0xC8 - 0xA8];
    s32 color;
    u8 padCC[4];
    s32 color2;
    s32 width;
    u8 padD8[0xF4 - 0xD8];
    struct Beam *next;
} Beam;

extern Cam *D_80058C98;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s16 D_80058DCC;
extern s16 D_8005B5D0;
extern s16 D_8005B680;
extern s32 D_80115ED4;
extern s32 D_80115ED8;
extern s32 D_800569BC;
extern s32 D_80118948[];

void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
s32 Math_RandRange(s32 lo, s32 hi);
void Fx_DrawFlareSprite(s32 *sxy, s32 depth, s32 color, s32 color2, s32 owner, s32 size);
void Fx_DrawScreenLineQuad(s32 *sxy0, s32 *sxy1, s32 d0, s32 d1, s32 color, s32 width);

void Beam_DrawFlares(Beam *b) {
    VECTOR v;
    VECTOR d;
    VECTOR p0;
    VECTOR p1;
    SVECTOR sv0;
    SVECTOR sv1;
    s32 sxy0[2];
    s32 sxy1[2];
    s32 p;
    s32 *mat;
    s32 *tr;
    Cam *cam;
    s32 shift;
    s32 bits;
    s32 depth0, depth1;
    s32 color;
    s32 width;
    s32 angle;
    s32 end;
    s32 i;
    s32 t;
    s32 raw_angle;
    s32 scale;

    tr = D_8005B414;
    mat = tr - 5;
    tr[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    for (; b != 0; b = b->next) {
        if (b->active != 0 && b->hiddenA == 0 && b->hiddenB == 0) {
            shift = 0;
            cam = D_80058C98;
            v.vx = b->ex - cam->x;
            v.vy = b->ey - cam->y;
            v.vz = b->ez - cam->z;
            bits = ABS(v.vx) | ABS(v.vy) | ABS(v.vz);
            while (bits >= 0x4000) {
                bits >>= 1;
                shift++;
            }
            sv0.vx = v.vx >> shift;
            sv0.vy = v.vy >> shift;
            sv0.vz = v.vz >> shift;
            depth0 = RotTransPers(&sv0, sxy0, &p, &p) << (shift + 2);
            if (depth0 > 0) {
                color = b->color | 0x2E000000;
                Fx_DrawFlareSprite(sxy0, depth0, color, 0x2E808080, b->owner, (b->width << 8) >> 12);
            }
        }
        if ((b->flags & 1) && b->hiddenA == 0 && b->hiddenB == 0 && b->type != 3
            && (b->owner != D_80115ED4 || D_80058DCC != 0 || D_8005B5D0 != 0)
            && (b->owner != D_80115ED8 || D_80058DCC != 1 || D_8005B680 != 0)) {
            v.vx = b->sx - D_80058C98->x;
            v.vy = b->sy - D_80058C98->y;
            v.vz = b->sz - D_80058C98->z;
            d.vx = (b->ex - b->sx) >> 4;
            d.vy = (b->ey - b->sy) >> 4;
            d.vz = (b->ez - b->sz) >> 4;
            color = b->color | 0x2E000000;
            width = (b->width * Math_RandRange(0x96, 0xC8)) >> 12;
            shift = 0;
            p0.vx = v.vx;
            p0.vy = v.vy;
            p0.vz = v.vz;
            p1.vx = v.vx + ((d.vx * 100) >> 8);
            p1.vy = v.vy + ((d.vy * 100) >> 8);
            p1.vz = v.vz + ((d.vz * 100) >> 8);
            bits = ABS(p0.vx) | ABS(p0.vy) | ABS(p0.vz) | ABS(p1.vx) | ABS(p1.vy) | ABS(p1.vz);
            while (bits >= 0x4000) {
                bits >>= 1;
                shift++;
            }
            sv0.vx = p0.vx >> shift;
            sv0.vy = p0.vy >> shift;
            sv0.vz = p0.vz >> shift;
            sv1.vx = p1.vx >> shift;
            sv1.vy = p1.vy >> shift;
            sv1.vz = p1.vz >> shift;
            depth0 = RotTransPers(&sv0, sxy0, &p, &p);
            shift += 2;
            depth0 <<= shift;
            shift = RotTransPers(&sv1, sxy1, &p, &p) << shift;
            scale = depth0 >> 13;
            if (scale != 0) width *= scale;
            if (width > 0x1000) width = 0x1000;
            Fx_DrawScreenLineQuad(sxy0, sxy1, depth0, shift, color, width);
            Fx_DrawScreenLineQuad(sxy0, sxy1, depth0, shift, b->color2 | 0x2E000000, width >> 1);
            if (depth0 > 0) {
                Fx_DrawFlareSprite(sxy0, depth0, color, 0x2E808080, b->owner, 0x100);
            }
        }
        if ((b->flags & 0x60) && b->hiddenA == 0 && b->hiddenB == 0 && (b->flags & 0x8000)) {
            v.vx = b->sx - D_80058C98->x;
            v.vy = b->sy - D_80058C98->y;
            v.vz = b->sz - D_80058C98->z;
            d.vx = (b->ex - b->sx) >> 4;
            d.vy = (b->ey - b->sy) >> 4;
            d.vz = (b->ez - b->sz) >> 4;
            if (b->flags & 0x40) {
                raw_angle = D_800569BC * 900;
            } else {
                raw_angle = D_800569BC << 8;
            }
            angle = raw_angle & 0xFFF;
            color = b->color2 | 0x2E000000;
            width = (b->width * 200) >> 12;
            for (i = 0; i < 4; i++) {
                s32 ax, ay, az, bx, by, bz;
                angle = (angle + D_80118948[i]) & 0xFFF;
                t = angle + 200;
                end = 0x1000;
                if (t < 0x1001) end = t;
                shift = 0;
                ax = d.vx * angle;
                ay = d.vy * angle;
                az = d.vz * angle;
                t = end;
                bx = d.vx * t;
                by = d.vy * t;
                bz = d.vz * t;
                p0.vx = v.vx + (ax >> 8);
                p0.vy = v.vy + (ay >> 8);
                p0.vz = v.vz + (az >> 8);
                p1.vx = v.vx + (bx >> 8);
                p1.vy = v.vy + (by >> 8);
                p1.vz = v.vz + (bz >> 8);
                bits = ABS(p0.vx) | ABS(p0.vy) | ABS(p0.vz) | ABS(p1.vx) | ABS(p1.vy) | ABS(p1.vz);
                while (bits >= 0x4000) {
                    bits >>= 1;
                    shift++;
                }
                sv0.vx = p0.vx >> shift;
                sv0.vy = p0.vy >> shift;
                sv0.vz = p0.vz >> shift;
                sv1.vx = p1.vx >> shift;
                sv1.vy = p1.vy >> shift;
                sv1.vz = p1.vz >> shift;
                depth0 = RotTransPers(&sv0, sxy0, &p, &p) << (shift + 2);
                Fx_DrawScreenLineQuad(sxy0, sxy1, depth0, RotTransPers(&sv1, sxy1, &p, &p) << (shift + 2), color, width);
            }
        }
    }
}
