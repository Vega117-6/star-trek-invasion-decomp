/** Fx_DrawGlowDiscQueue @ 0x800338E4 (SLUS_009.24) [confirmed]
 * Verified: if 0x80056B84!=0 zeroes translation (0x8005B414..1C), SetRotMatrix/SetTransMatrix(0x8005B400), calls
 * Fx_DrawSpriteList(0x80056B80, count, cam+8, 0x8005C370) and zeroes the count (the queue lasts one frame).
 * Called from Game_Main. Renamed together with Fx_AddSprite.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz; } SVEC3;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct {
    u8 pad0[0x14];
    SVEC3 pos;          /* 0x14 */
} Obj;

typedef struct {
    s32 queue[5];       /* 0x00 */
    s32 cdHandle;       /* 0x14 */
    s16 count;          /* 0x18 */
    s16 writeIndex;     /* 0x1A */
    s16 readIndex;      /* 0x1C */
    s16 busy;           /* 0x1E */
} VoiceState;

void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void Fx_DrawGlowDiscList(void *list, s32 count, void *camPos, s32 viewport);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);

void *D_80056B80;
s32 D_80056B84;
extern u8 *g_CurrentCamera;
extern MATRIX D_8005B400;
extern s16 D_8005C370;
extern VoiceState D_80066608;

void Fx_DrawGlowDiscQueue(void) {
    void *list;
    s32 count;

    if (D_80056B84 != 0) {
        D_8005B400.t[0] = 0;
        D_8005B400.t[1] = 0;
        D_8005B400.t[2] = 0;
        SetRotMatrix(&D_8005B400);
        SetTransMatrix(&D_8005B400);
        count = D_80056B84;
        list = D_80056B80;
        if (count != 0) {
            Fx_DrawGlowDiscList(list, count, g_CurrentCamera + 8, D_8005C370);
        }
        D_80056B84 = 0;
    }
}

void Voice_Queue(s32 id) {
    if (D_80066608.busy == 0 && D_80066608.count < 5) {
        D_80066608.queue[D_80066608.writeIndex] = id;
        if (++D_80066608.writeIndex >= 5) {
            D_80066608.writeIndex = 0;
        }
        D_80066608.count++;
    }
}

s32 Obj_GetDistance(Obj *a, Obj *b) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = b->pos.vx - a->pos.vx;
    dy = b->pos.vy - a->pos.vy;
    dz = b->pos.vz - a->pos.vz;
    return Math_ApproxDistance3(dx, dy, dz);
}
