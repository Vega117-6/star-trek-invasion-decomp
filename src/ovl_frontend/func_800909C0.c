/** Movie_GetNextFrame @ 0x800909C0 (FRONTEND.OVL) [confirmed]
 * Waits for a frame from the ring (StGetNext 0x800476D0), marks the end at the last frame and, on the first one,
 * computes size/centering and clears VRAM
 */
#include "common.h"

typedef struct URect {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} URect;

typedef struct SRect {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} SRect;

typedef struct MovieInfo {
    s32 isDouble;
    s32 pad04[4];
    s32 frameId;
    s32 lastFrame;
} MovieInfo;

typedef struct StFrame {
    s32 pad00[2];
    u32 frameNo;
    s32 pad0C;
    u16 width;
    u16 height;
} StFrame;

typedef struct Movie {
    u8 pad00[0x1C];
    URect rects[2];
    s32 curRect;
    SRect clip;
    s32 pixels;
    s32 screenH;
    u8 pad40[4];
    s32 done;
    u8 pad48[0x38];
    MovieInfo *info;
} Movie;

s32 StGetNext(s32 *, StFrame **);
void ClearImage(s16 *, s32, s32, s32);

s32 Movie_GetNextFrame(Movie *m) {
    s16 rect[4];
    s32 res;
    StFrame *frame;
    s32 t;

    while (StGetNext(&res, &frame) != 0) {
    }
    if (frame->frameNo >= (u32)m->info->lastFrame) {
        m->done = 1;
    }
    if (frame->frameNo == m->info->frameId) {
        rect[2] = 0x140;
        rect[3] = m->screenH * 2;
        rect[0] = 0;
        rect[1] = 0;
        m->rects[0].w = frame->width;
        m->rects[0].x = (0x140 - frame->width) >> 1;
        if (m->info->isDouble != 0) {
            rect[2] += 0xA0;
            m->rects[0].w = m->rects[0].w + ((s16)m->rects[0].w >> 1);
            m->rects[0].x = m->rects[0].x + ((s16)m->rects[0].x >> 1);
        }
        m->rects[1].x = m->rects[0].x;
        m->rects[1].w = m->rects[0].w;
        t = (m->screenH - frame->height) >> 1;
        m->rects[0].y = t;
        m->rects[1].y = t + m->screenH;
        m->rects[0].h = m->rects[1].h = frame->height;
        m->clip.x = m->rects[m->curRect].x;
        m->clip.y = m->rects[m->curRect].y;
        m->clip.h = frame->height;
        t = (m->info->isDouble + 2) * 8;
        m->clip.w = t;
        m->pixels = (s16)t * m->clip.h >> 1;
        ClearImage(rect, 0, 0, 0);
    }
    return res;
}
