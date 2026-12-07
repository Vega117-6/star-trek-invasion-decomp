/** Fx_DrawSuns @ 0x80023994 (SLUS_009.24) [confirmed]
 * for each sun (list 0x8005BBC0, max 3, count 0x800569A4 in main RAM, not scratchpad) with +0x364!=0:
 * RotTransPers of +0x298; if SZ>0x19 and flags clear, calls Fx_DrawLensFlare; then, with one player
 * (0x80058DCA==1), counts how many of the 22 samples read on the previous frame (StoreImage of 1 word at the
 * previous position +0x2A8/0x2AA + table offset +0x240 scaled by camera zoom cam+0xAC, memory
 * +0x2B0+viewport*0x58) differ by >0x14 from the reference +0x36A (low or high byte per +0x36C); visibility
 * +0x368 = 0x1000 - n*0x1000/33; then Fx_DrawSunSprite (sprite index 1 of the table *0x80056B68, OT slot 0xC17,
 * semi-transparent, colour 0x402525 solid or scaled), Fx_DrawSunCorona and Fx_DrawSunGlowRings; saves the
 * position for the next frame (x+0x100 for viewport 1); called from Game_Main per viewport if 0x8011A164==0;
 * guard 0x80058DDA==0 and 0x80056A9C!=0.
 */
#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 vx, vy;
} DVECTOR;

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    u8 pad0[0x12];
    s16 spin;
} CamObj;

typedef struct {
    u8 pad0[4];
    CamObj *obj;
    u8 pad8[0xAC - 8];
    s16 scale;
} Cam;

typedef struct {
    u8 pad0[0x230];
    s32 coreColor;
    u8 pad234[0xC];
    s16 offs[22][2];
    SVECTOR pos;
    DVECTOR cur[2];
    DVECTOR prev[2];
    u8 img[2][22][4];
    u8 pad360[4];
    s16 active;
    s16 rings;
    s16 fade;
    s16 level;
    s16 flare;
    s16 size;
    s16 angle[2];
} Sun;

typedef struct {
    s16 w, h;
} ImgInfo;

extern Cam *D_80058C98;
extern s16 D_80058DDA[];
extern s32 D_80056A9C;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
s32 D_800569A4;
extern Sun *D_8005BBC0[];
extern s16 D_80058DCA;
typedef struct {
    s16 v;
} GameS16;
extern GameS16 D_80058DCC;
#define CUR_PLAYER D_80058DCC.v
extern ImgInfo *D_8005C468;
s16 D_800569A8;
s16 D_800569AA;
extern u8 *D_80056B68;

void SetRotMatrix(s32 *m);
void SetTransMatrix(s32 *m);
s32 RotTransPers(SVECTOR *v, DVECTOR *sxy, s32 *p, s32 *flag);
void Fx_DrawLensFlare(SVECTOR *pos, s32 flare);
void StoreImage(RECT *r, void *p);
void Fx_DrawSunSprite(void *tex, DVECTOR *sxy, s32 mode, s32 color, s32 semi, s32 size, s32 angle);
void Fx_DrawSunCore(Sun *sun, DVECTOR *sxy, s32 color, s32 scale);
void Fx_DrawSunGlowRings(Sun *sun, DVECTOR *sxy, s32 rings, s32 scale);

#define FLD(s, o) (*(s16 *)((u8 *)(s) + (o)))

void Fx_DrawSuns(void)
{
    DVECTOR sxy[2];
    s32 p;
    s32 flag;
    s32 i;
    s32 scale;
    Sun *sun;
    SVECTOR *pos;
    s32 j;
    s32 count;
    s32 c;
    s32 d;
    u8 *img;
    u8 *q;
    s16 *offs;
    s32 baseX;
    s32 baseY;
    s32 h;
    s32 r, g, b;
    s32 color;
    s16 spin;
    s32 fade;
    s32 *t;
    s32 *mat;

    sun = (Sun *)D_80058DDA;
    c = *(s16 *)sun;
    q = (u8 *)D_80058C98;
    scale = ((Cam *)q)->scale;
    r = 0x25;
    g = 0x25;
    b = 0x40;
    if (c != 0) {
        return;
    }
    if (D_80056A9C == 0) {
        return;
    }
    t = D_8005B414;
    mat = t - 5 + ((u32)sun >> 31 >> 1);
    t[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    for (i = 0; i < D_800569A4; i++) {
        sun = D_8005BBC0[i];
        if (sun->active == 0) {
            continue;
        }
        pos = &sun->pos;
        if (RotTransPers(pos, &sxy[0], &p, &flag) >= 0x1A && !(flag & 0xFFFF0000)) {
            s32 unused[1];
            Fx_DrawLensFlare(pos, sun->flare);
            count = 0;
            if (D_80058DCA == 1) {
                q = sun->img[CUR_PLAYER][0];
                for (j = 0; j < 22; j++, q += 4) {
                    if (sun->flare == 0) {
                        color = q[0];
                    } else {
                        color = q[1];
                    }
                    d = color - sun->level;
                    if (d < 0) {
                        d = -d;
                    }
                    if (d > 20) {
                        count++;
                        d = 0;
                    }
                }
            }
            h = D_8005C468->h;
            offs = sun->offs[0];
            img = sun->img[CUR_PLAYER][0];
            baseX = sun->prev[CUR_PLAYER].vx;
            baseY = sun->prev[CUR_PLAYER].vy;
            for (j = 0; j < 22; j++) {
                D_800569A8 = baseX + ((offs[0] * scale) >> 12);
                D_800569AA = baseY + ((*(s16 *)((u8 *)offs + 2) * scale) >> 12);
                if ((u16)D_800569A8 < 0x200 && (u16)D_800569AA < 0x100) {
                    D_800569AA += h;
                    StoreImage((RECT *)&D_800569A8, img);
                }
                img += 4;
                offs += 2;
            }
            if (count > 0) {
                sun->fade = 0x1000 - (((s16)count << 12) / 33);
            } else {
                sun->fade = 0x1000;
            }
            if (sun->fade != 0x1000) {
                color = ((r * sun->fade) >> 12) + (((g * sun->fade) >> 12) << 8) + (((b * sun->fade) >> 12) << 16);
            } else {
                color = r + (g << 8) + (b << 16);
            }
            spin = D_80058C98->obj->spin;
            if (spin != 0) {
                sun->angle[CUR_PLAYER] -= spin;
            }
            Fx_DrawSunSprite(D_80056B68 + 0x10, &sxy[0], 0xC17, color, 1, (sun->size * scale) >> 12, sun->angle[CUR_PLAYER]);
            Fx_DrawSunCore(sun, &sxy[0], sun->coreColor, scale);
            Fx_DrawSunGlowRings(sun, &sxy[0], sun->rings, scale);
        }
        sun->prev[CUR_PLAYER].vx = sun->cur[CUR_PLAYER].vx;
        sun->prev[CUR_PLAYER].vy = sun->cur[CUR_PLAYER].vy;
        if (CUR_PLAYER == 1) {
            sxy[0].vx += 0x100;
        }
        sun->cur[CUR_PLAYER].vx = sxy[0].vx;
        sun->cur[CUR_PLAYER].vy = sxy[0].vy;
    }
}
