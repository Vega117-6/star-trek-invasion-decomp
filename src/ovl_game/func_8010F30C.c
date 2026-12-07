/** Fx_UpdateFlares @ 0x8010F30C (GAME.OVL) [confirmed]
 * Called by Fx_DrawAll. For the 10 flares of 0x801206F8 (+0 flags: bit 0 attached; +2 life; +4 angle; +6
 * viewport; +8 size; +0xC/+0x10 colors; +0x24 screen xy; +0x28 object; +0x2C matrix; +0x30 offset): attached =
 * ApplyMatrixLV(matrix, offset) + object pos - camera, shifted down until 0x3FFF, GTE rtps (stsxy/stszotz), side
 * = clamp(0x40000/z*0x14>>5, 8, 100); skipped if the object is player 1 or 2 seen from its own camera; not
 * attached (flag 0): screen xy +0x24 and size +8, drawn only in viewport +6 == DAT_80058DCC. For each, 2
 * POLY_FT4 (0x28 bytes, tag 0x09000000, Gfx_AddPrimByDepthLen z, minus 15000 if viewport < 0): the second is the
 * same quad at half side with color B, colors +0xC and +0x10 scaled with Gfx_ScaleColor(life*0x200) (code 0x2E),
 * UV 0x8011E0B0 (atlas+0x1160). Life drops by 1 per frame (not while paused).
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y; } DVECTOR;
typedef struct {
    u32 tag;
    u32 rgbc;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u32 uv2;
    s16 x3, y3;
    u32 uv3;
} PolyFT4;
typedef struct {
    u8 pad00[0x14];
    s32 x, y, z;
} FlareObj;
typedef struct {
    u8 pad00[4];
    FlareObj *obj;
    s32 x, y, z;
} FlareCam;
typedef struct {
    u16 flags;
    s16 timer;
    s16 angle;
    s16 cam;
    s32 size;
    s32 color0;
    s32 color1;
    u8 pad14[0x10];
    s32 sxy;
    FlareObj *obj;
    MATRIX *mat;
    VECTOR ofs;
} Flare;

extern void ApplyMatrixLV(MATRIX *m, VECTOR *in, VECTOR *out);
extern s32 Gfx_ScaleColor(s32 color, s32 scale);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern PolyFT4 *D_80056B18;
extern FlareCam *g_CurrentCamera;
extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern MATRIX D_8005B400;
extern s16 D_8005B5D0;
extern s16 D_8005B680;
extern FlareObj *g_PlayerShips;
extern FlareObj *D_80115ED8;
extern u32 D_8011E0B0[4];
extern Flare D_801206F8[10];

void Fx_UpdateFlares(void) {
    s32 vis[2];
    union { DVECTOR v; s32 w; s32 pad[2]; } sxy;
    VECTOR v;
    SVECTOR sv;
    s32 flag;
    s32 otz;
    s32 step;
    s32 i;
    s32 shift;
    s32 m;
    s32 size;
    s32 scale;
    s32 s, c;
    s32 num;
    s32 k;
    s32 none;
    FlareObj *obj;
    Flare *fl;

    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    step = 1 - D_80058DCC;
    vis[0] = D_8005B5D0 == 0;
    if (D_80058DCA >= 2) {
        vis[1] = D_8005B680 == 0;
    }
    none = -1;
    for (i = 0, fl = D_801206F8; i < 10; i++, fl++) {
        if (fl->timer == 0) continue;
        if (fl->flags & 1) {
            obj = fl->obj;
            if (obj == g_PlayerShips && vis[0] && g_CurrentCamera->obj == obj) goto hide;
            if (obj == D_80115ED8 && vis[1] && g_CurrentCamera->obj == obj) goto hide;
            {
                ApplyMatrixLV(fl->mat, &fl->ofs, &v);
                v.vx += fl->obj->x - g_CurrentCamera->x;
                v.vy += fl->obj->y - g_CurrentCamera->y;
                v.vz += fl->obj->z - g_CurrentCamera->z;
                shift = 0;
                m = __builtin_abs(v.vx) | __builtin_abs(v.vy) | __builtin_abs(v.vz);
                while (m >= 0x4000) {
                    m >>= 1;
                    shift++;
                }
                sv.vx = v.vx >> shift;
                sv.vy = v.vy >> shift;
                sv.vz = v.vz >> shift;
                gte_SetRotMatrix(&D_8005B400);
                gte_SetTransMatrix(&D_8005B400);
                gte_ldv0(&sv);
                gte_rtps();
                gte_stsxy(&sxy);
                gte_stdp(&flag);
                gte_stflg(&flag);
                gte_stszotz(&otz);
                if (otz <= 0) goto hide;
                {
                    m = otz << (shift + 2);
                    otz = m;
                    size = (fl->flags & 2 ? 0x2000000 : 0x40000) / m;
                    size = (size * 20) >> 5;
                    if (size > 100) size = 100;
                    if (size < 8) size = 8;
                }
            }
        } else {
            k = fl->cam;
            size = 0;
            if (vis[k] != 0) {
                if (k == D_80058DCC) {
                    size = fl->size;
                    otz = 0;
                    sxy.w = fl->sxy;
                } else {
                hide:
                    otz = none;
                    size = 0;
                }
            } else {
                fl->timer = 0;
                otz = none;
            }
        }
        if (otz >= 0) {
            if (fl->cam < 0) {
                otz -= 15000;
                if (otz < 0) otz = 0;
            }
            scale = fl->timer << 9;
            size = (size * scale) >> 11;
            s = rsin(fl->angle) * size;
            c = rcos(fl->angle) * size;
            D_80056B18->x0 = sxy.v.x + (s >> 12);
            D_80056B18->y0 = sxy.v.y - (c >> 13);
            D_80056B18->x1 = sxy.v.x + (c >> 12);
            D_80056B18->y1 = sxy.v.y + (s >> 13);
            D_80056B18->x2 = sxy.v.x - (c >> 12);
            D_80056B18->y2 = sxy.v.y - (s >> 13);
            D_80056B18->x3 = sxy.v.x - (s >> 12);
            D_80056B18->y3 = sxy.v.y + (c >> 13);
            *(s32 *)&D_80056B18->rgbc = Gfx_ScaleColor(fl->color0, scale);
            *(s32 *)&D_80056B18->uv0 = D_8011E0B0[0];
            *(s32 *)&D_80056B18->uv1 = D_8011E0B0[1];
            *(s32 *)&D_80056B18->uv2 = D_8011E0B0[2];
            *(s32 *)&D_80056B18->uv3 = D_8011E0B0[3];
            Gfx_AddPrimByDepthLen(otz, D_80056B18, 0x09000000);
            D_80056B18++;
            D_80056B18->x0 = sxy.v.x + (s >> 13);
            D_80056B18->y0 = sxy.v.y - (c >> 14);
            D_80056B18->x1 = sxy.v.x + (c >> 13);
            D_80056B18->y1 = sxy.v.y + (s >> 14);
            D_80056B18->x2 = sxy.v.x - (c >> 13);
            D_80056B18->y2 = sxy.v.y - (s >> 14);
            D_80056B18->x3 = sxy.v.x - (s >> 13);
            D_80056B18->y3 = sxy.v.y + (c >> 14);
            *(s32 *)&D_80056B18->uv0 = D_8011E0B0[0];
            *(s32 *)&D_80056B18->uv1 = D_8011E0B0[1];
            *(s32 *)&D_80056B18->uv2 = D_8011E0B0[2];
            *(s32 *)&D_80056B18->uv3 = D_8011E0B0[3];
            *(s32 *)&D_80056B18->rgbc = Gfx_ScaleColor(fl->color1, scale);
            Gfx_AddPrimByDepthLen(otz, D_80056B18, 0x09000000);
            D_80056B18++;
        }
        if (fl->timer != 0) fl->timer -= step;
    }
}
