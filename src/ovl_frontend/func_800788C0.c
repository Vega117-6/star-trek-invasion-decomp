/** WidgetAnim_HighlightClip @ 0x800788C0 (FRONTEND.OVL) [confirmed]
 * Partly read: Tween_Step, then rebuilds the DRAWENV of the current buffer (ctx+0x3C/0x40) with clip and offset
 * taken from the tween and SetDrawEnv; closes the +0x12 count when the tween ends.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))
typedef s32 M2C_UNK;

typedef struct {
    u16 clipX;
    u16 clipY;
    u16 clipW;
    u16 clipH;
    u16 ofsX;
    u16 ofsY;
    u8 unk0C[0x0C];
    u8 flag18;
    u8 rest[0x5C - 0x19];
} DrawEnvHead;

typedef struct {
    s32 w[4];
} Quad;

typedef struct {
    s32 w[3];
} Triple;

M2C_UNK SetDrawEnv(s32, void *);
s32 Tween_Step(void *);

void WidgetAnim_HighlightClip(void *arg0, void *arg1, void *arg2) {
    DrawEnvHead env;
    void *tween;
    s32 idx;
    s32 offX;
    s32 offY;
    u16 newClipH;
    void **src;
    Quad *srcQuad;
    Quad *dstQuad;
    Quad *end;
    u8 frames;

    tween = FIELD(arg2, void *, 0x10);
    if (Tween_Step(tween) == 1) {
        frames = FIELD(arg1, u8, 0x12);
        if (frames != 0) {
            FIELD(arg1, u8, 0x12) = frames - 1;
        }
    }
    idx = FIELD(arg0, s32, 0x4C);
    src = (void **)((u8 *)arg0 + 0x3C) + idx;
    srcQuad = (Quad *)*src;
    offX = (u32)(FIELD(tween, s32, 0) + 0x8000) >> 16;
    offY = (u32)(FIELD(tween, s32, 0xC) + 0x8000) >> 16;
    dstQuad = (Quad *)&env;
    end = (Quad *)((u8 *)srcQuad + 0x50);
    do {
        *dstQuad = *srcQuad;
        srcQuad++;
        dstQuad++;
    } while (srcQuad != end);
    *(Triple *)dstQuad = *(Triple *)srcQuad;

    env.clipX += offX;
    env.clipY += offY;
    env.clipW = FIELD(tween, u16, 0x1C);
    newClipH = FIELD(tween, u16, 0x1E);
    env.ofsX += offX;
    env.ofsY += offY;
    env.flag18 = 0;
    env.clipH = newClipH;
    SetDrawEnv(FIELD(arg2, s32, idx * 4 + 8), &env);
}
