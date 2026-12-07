/** Screen_ScreenAdjust_Handler @ 0x8007DD30 (FRONTEND.OVL) [confirmed]
 * Handler of screen 4 (descriptor 0x800979E0): enters Pool_Alloc(6) with the x/y offset from options+0x10/+0x12,
 * then ScreenAdjust_HandleInput/Restore/ApplyAndClose, exit Pool_Free.
 */
#include "common.h"

typedef struct { u8 pad[0x10]; u16 width; u16 height; } ScreenInfo;
typedef struct {
    u8 pad0[0x10];
    ScreenInfo *info;
    volatile s32 mode;
    u8 pad18[4];
    s32 selected;
} ScreenObj;
typedef struct {
    s16 pad0[2];
    s16 width;
    s16 height;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} AdjustData;
typedef struct {
    u8 pad0[4];
    AdjustData *data;
    u8 pad8[0xA];
    u8 busy;
    s8 state;
} AdjustState;
extern void *Pool_Alloc(s32 size);
extern void Pool_Free(void *p);
extern s32 Frontend_ReadMenuInput(void);
extern void ScreenAdjust_ApplyAndClose(ScreenObj *obj, AdjustState *st);
extern void ScreenAdjust_Restore(ScreenObj *obj, AdjustState *st);
extern void ScreenAdjust_HandleInput(ScreenObj *obj, AdjustState *st);
extern void Snd_Play(s32 id, s32 arg);

void Screen_ScreenAdjust_Handler(ScreenObj *obj, AdjustState *st, s32 phase) {
    AdjustData *d;

    if (phase == 2) {
        Pool_Free(st->data);
    } else if (phase == 0) {
        d = Pool_Alloc(6);
        st->data = d;
        d->width = obj->info->width;
        d->height = obj->info->height;
        d->x = d->width << 16;
        d->w = 0x3800;
        d->h = 0x2800;
        d->y = d->height << 16;
    } else if (st->busy == 0) {
        s32 sel = st->state;
        if (sel != -1) {
            obj->selected = sel;
            obj->mode = 1;
        } else {
            phase = Frontend_ReadMenuInput();
            if (phase & 0x1000) {
                ScreenAdjust_ApplyAndClose(obj, st);
                st->state = 2;
                Snd_Play(0xBB, 0xF);
            } else if (phase & 0x4000) {
                ScreenAdjust_Restore(obj, st);
                ScreenAdjust_ApplyAndClose(obj, st);
                st->state = 2;
                Snd_Play(0xD5, 0xF);
            } else {
                ScreenAdjust_HandleInput(obj, st);
            }
        }
    }
}
