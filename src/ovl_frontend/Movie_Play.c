#include "common.h"
/** Movie_Play @ 0x80090220 (FRONTEND.OVL) [confirmed]
 * Plays an STR movie: prepares buffers and decoder, starts the CD read (0x8004489C on param+0xC), decode/display
 * loop with DISPENV at 0x8005BD50/52; Start skips (returns 0), X skips after param+0x1C frames; returns 1 at end
 * of movie
 */

#define ADDR(T, G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} DISPENV;

typedef struct {
    s32 f0;
    u32 *vlcbuf[2];
    s32 vlcid;
    u32 *imgbuf[2];
    s32 imgid;
    RECT rect[2];
    s32 rectid;
    RECT slice;
    s32 size;
    s32 screenH;
    s32 isdone;
    s32 state;
    s32 f48;
    s32 f4C;
    s32 busy;
    DISPENV disp;
} MovieEnv;

typedef struct {
    s32 f0;
    u8 pad0[0xC - 4];
    s32 pos;
    u8 pad1[0x18 - 0x10];
    s32 f18;
    s32 duration;
} MovieDesc;

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

extern MovieEnv D_800AFB28;
extern u16 D_8005BD50, D_8005BD52;
extern s32 D_800AFB78;
extern s32 D_800AFB6C;
extern s16 D_800AFB84[], D_800AFB86[];
extern u8 D_800AFB8D;
extern s32 D_80056BC0, D_80056BA4;

extern void Movie_InitDecodeEnv(MovieEnv *, MovieDesc *);
extern void CdIntToPos(s32, CdlLOC *);
extern void Movie_StartStream(CdlLOC *, void (*)(void));
extern void func_800907C4(void);
extern void Movie_DecodeNextFrame(MovieEnv *);
extern void Movie_WaitDecode(MovieEnv *);
extern s32 VSync(s32);
extern void DecDCTin(u32 *, s32);
extern void DecDCTout(u32 *, s32);
extern void SetDefDispEnv(DISPENV *, s32, s32, s32, s32);
extern void Pad_Read(void);
extern void DecDCToutCallback(void (*)(void));
extern void DrawSync(s32);
extern void ClearImage(RECT *, s32, s32, s32);
extern void StUnSetRing(void);
extern void DecDCTReset(s32);
extern void CdControlB(s32, u8 *, u8 *);
extern void Snd_SetCdVolume(s32);
extern void Movie_RestoreCallbacks(MovieEnv *);

s32 Movie_Play(MovieDesc *m) {
    s32 result;
    s32 start;
    s32 h;
    CdlLOC loc;
    RECT r;

    m->f18 -= 4;
    Movie_InitDecodeEnv(&D_800AFB28, m);
    result = 1;
    CdIntToPos(m->pos, &loc);
    Movie_StartStream(&loc, func_800907C4);
    *(volatile s32 *)&D_800AFB78 = -1;
    Movie_DecodeNextFrame(&D_800AFB28);
    start = VSync(-1);
    D_800AFB6C = 0;
    do {
        DecDCTin(D_800AFB28.vlcbuf[D_800AFB28.vlcid], m->f0 + 2);
        if (D_800AFB28.busy != 0) {
            volatile s32 *bp = &D_800AFB78;
            do {
            } while (*bp != 0);
        }
        do {
        DecDCTout(D_800AFB28.imgbuf[D_800AFB28.imgid], D_800AFB28.size);
        Movie_DecodeNextFrame(&D_800AFB28);
        Movie_WaitDecode(&D_800AFB28);
            h = D_800AFB28.rectid ? 0 : D_800AFB28.screenH;
        } while (0);
        SetDefDispEnv(ADDR(DISPENV, D_800AFB28.disp), 0, h, 0x140, ((volatile s32 *)&D_800AFB28.disp)[-6]);
        D_800AFB84[0] = D_8005BD50;
        D_800AFB86[0] = D_8005BD52;
        if (m->f0 != 0) {
            D_800AFB8D = 1;
        }
        D_800AFB78 = 1;
        Pad_Read();
        if (VSync(-1) - start > m->duration) {
            if (D_80056BC0 & 8) {
                result = 0;
                break;
            }
            if (D_80056BA4 & 0x4000) {
                break;
            }
        }
    } while (D_800AFB6C != 2);
    {
        volatile s32 *bp = &D_800AFB78;
        do {
        } while (*bp != 0);
    }
    DecDCToutCallback(0);
    DrawSync(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x200;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    r.x = 0;
    r.y = 0x100;
    r.w = 0x200;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    StUnSetRing();
    DecDCTReset(0);
    CdControlB(9, 0, 0);
    Snd_SetCdVolume(0);
    Movie_RestoreCallbacks(&D_800AFB28);
    return result;
}
