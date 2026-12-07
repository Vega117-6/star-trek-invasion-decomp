#include "common.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    u32 *imgbuf[2];
    s32 rewrite_idx;
    RECT rect[2];
    s32 rectid;
    RECT slice;
    s32 size;
    s32 pad;
    s32 isdone;
} DecEnv;

extern s32 *D_800AFBA8;
extern s32 D_80069AEC;
extern DecEnv D_800AFB38;
extern s32 D_800AFB60;
extern s32 D_800AFB68;

void Lib_StReadyCallback(void);
void DecDCTout(u32 *, s32);
void LoadImage(RECT *, u32 *);

void func_800907C4(void) {
    RECT snap_rect;
    s32 id;

    if (*D_800AFBA8 != 0 && D_80069AEC != 0) {
        Lib_StReadyCallback();
        D_80069AEC = 0;
    }
    id = D_800AFB38.rewrite_idx;
    snap_rect = D_800AFB38.slice;
    D_800AFB38.rewrite_idx = D_800AFB38.rewrite_idx ? 0 : 1;
    D_800AFB38.slice.x += D_800AFB38.slice.w;
    if (D_800AFB38.slice.x < D_800AFB38.rect[D_800AFB38.rectid].x + D_800AFB38.rect[D_800AFB38.rectid].w) {
        DecDCTout(D_800AFB38.imgbuf[D_800AFB38.rewrite_idx], D_800AFB38.size);
    } else {
        D_800AFB38.isdone = 1;
        D_800AFB38.rectid ^= 1;
        D_800AFB38.slice.x = D_800AFB38.rect[D_800AFB38.rectid].x;
        D_800AFB38.slice.y = D_800AFB38.rect[D_800AFB38.rectid].y;
    }
    LoadImage(&snap_rect, D_800AFB38.imgbuf[id]);
}
