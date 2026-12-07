/** Gfx_InitDoubleBuffer @ 0x8002978C (SLUS_009.24) [confirmed]
 * ResetGraph(1) and SetDefDrawEnv/SetDefDispEnv for two buffers (0x8005C378 at y=0 and 0x8005C3F0 at y=0x100,
 * step 0x78); PAL height if 0x8005C372==1; then SetDrawEnv in the DR_ENVs at +0x1C; 0x8005C468 = current buffer.
 */
#include "common.h"

typedef struct { s16 x, y, w, h; } RECT;
typedef struct {
    RECT clip; s16 ofs[2]; RECT tw; u16 tpage; u8 dtd; u8 dfe; u8 isbg; u8 r0, g0, b0; u32 dr_env[16];
} DRAWENV;
typedef struct { RECT disp; RECT screen; u8 isinter; u8 isrgb24; u8 pad0; u8 pad1; } DISPENV;
typedef struct { DRAWENV draw; DISPENV disp; s32 extra[2]; } DB;
typedef struct {
    s16 width; s16 pad2; s16 height; s16 pad6; s16 pad8; s16 mode; s32 field_0C;
    DB db[2];
    DB *cdb;
    s32 field_104;
    s32 pad108[4];
    s16 screenX;
    s16 screenY;
} GfxState;

extern GfxState D_8005C368;
extern s32 D_800569B0;

void ResetGraph(s32 mode);
void SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
void SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
void SetDrawEnv(void *dr_env, DRAWENV *env);

void Gfx_InitDoubleBuffer(void)
{
    s32 dtd;

    D_8005C368.cdb = &D_8005C368.db[0];
    D_8005C368.field_0C = 0;
    D_8005C368.field_104 = -1;
    ResetGraph(1);
    SetDefDrawEnv(&D_8005C368.db[0].draw, 0, 0, D_8005C368.width, D_8005C368.height);
    SetDefDispEnv(&D_8005C368.db[0].disp, 0, 256, D_8005C368.width, D_8005C368.height);
    SetDefDrawEnv(&D_8005C368.db[1].draw, 0, 256, D_8005C368.width, D_8005C368.height);
    SetDefDispEnv(&D_8005C368.db[1].disp, 0, 0, D_8005C368.width, D_8005C368.height);
    dtd = D_800569B0;
    D_8005C368.db[0].draw.dtd = dtd;
    D_8005C368.db[1].draw.dtd = dtd;
    if (D_8005C368.mode == 1) {
        D_8005C368.db[1].disp.disp.h = D_8005C368.height;
        D_8005C368.db[0].disp.disp.h = D_8005C368.height;
    }
        D_8005C368.db[0].disp.isrgb24 = 0;
        D_8005C368.db[1].disp.isrgb24 = 0;
        D_8005C368.db[0].draw.isbg = 1;
        D_8005C368.db[0].draw.r0 = 0;
        D_8005C368.db[0].draw.g0 = 0;
        D_8005C368.db[0].draw.b0 = 0;
        D_8005C368.db[1].draw.isbg = 1;
        D_8005C368.db[1].draw.r0 = 0;
        D_8005C368.db[1].draw.g0 = 0;
        D_8005C368.db[1].draw.b0 = 0;
        D_8005C368.db[0].disp.isinter = 0;
        D_8005C368.db[1].disp.isinter = 0;
        D_8005C368.db[1].disp.screen.x = D_8005C368.screenX;
        D_8005C368.db[0].disp.screen.x = D_8005C368.screenX;
        D_8005C368.db[1].disp.screen.y = D_8005C368.screenY;
        D_8005C368.db[0].disp.screen.y = D_8005C368.screenY;
        D_8005C368.db[1].disp.screen.h = D_8005C368.height;
        D_8005C368.db[0].disp.screen.h = D_8005C368.height;
        D_8005C368.db[0].disp.pad0 = D_8005C368.mode;
        D_8005C368.db[1].disp.pad0 = D_8005C368.mode;
        SetDrawEnv(D_8005C368.db[0].draw.dr_env, &D_8005C368.db[0].draw);
        SetDrawEnv(D_8005C368.db[1].draw.dr_env, &D_8005C368.db[1].draw);
}
