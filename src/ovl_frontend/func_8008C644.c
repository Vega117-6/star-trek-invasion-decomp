/** MissionSelect_DrawTransition @ 0x8008C644 (FRONTEND.OVL) [confirmed]
 * Partly read: switch on state 0x800AF570 (7 cases, table 0x80074C48) that draws lines (Gfx_DrawLineG2), scales
 * the colors and draws models (Model_DrawAt) with Snd_Play; map animation; called from
 * Screen_MissionSelect_Handler.
 */
#include "common.h"

typedef struct {
    s16 x;
    s16 y;
} Point16;

typedef struct {
    s32 v[4];
} Vec4;

typedef struct {
    s16 state;
    u8 pad[98];
} ObjSlot;

extern s32 D_80056964;
extern s32 D_8005697C;
extern s32 g_FrameCounter;
extern s32 D_80059870[];
extern ObjSlot D_8005C9C0[];
extern Vec4 D_80074C38;

extern s32 D_800AF514;
extern s32 D_800AF518;
extern s32 D_800AF51C;
extern s32 D_800AF524[];
typedef struct { s32 v; } Box;
extern Box D_800AF528;
extern s32 D_800AF574;
extern s32 D_800AF538;
extern s32 D_800AF53C;
extern s32 D_800AF540;
extern s32 D_800AF570;
extern s32 D_800AF578;
extern s32 D_800AF57C;
extern s32 D_800AF580;
extern s32 D_800AF584;
extern s32 D_800AF58C;
extern s32 D_800AF590;
extern s32 D_800AF594;
extern s32 D_800AF59C;
extern s32 D_800AF5A0;
extern s32 D_800AF5A4;
extern s32 D_800AF5A8;
extern s32 D_800AF5AC;
extern s32 D_800AF5B0;
extern s32 D_800AF5B4;
extern s32 D_800AF5B8;
extern s32 D_800AF60C;
extern s32 D_800AF614;
extern s32 D_800AF618;
extern s32 D_800AF61C;
extern s32 D_800AF620;
extern s32 D_800AF630;
/* D_800AF554 and D_800AF574 live in the same object */
typedef struct {
    s32 model;
    s32 pad[7];
    s32 timer;
} TransState;
extern TransState D_800AF554;
#define MODEL D_800AF554.model
#define TIMER D_800AF554.timer

s32 Gfx_ScaleColor(s32 color, s32 scale);
void Gfx_DrawLineG2(Point16 *a, Point16 *b, s32 c0, s32 c1, s32 z, s32 flags);
void Math_SetIdentityMatrix(void *m);
void Model_DrawAt(s32 model, Vec4 *pos, void *m, s32 a, s32 b, s32 c, s32 d);
void Snd_Play(s32 id, s32 vol);

void MissionSelect_DrawTransition(void) {
    Point16 p0;
    Point16 p1;
    Vec4 pos;
    s32 x;
    s32 t;
    s32 saved;

    pos = D_80074C38;
    D_800AF614 = 0x808080;
    switch (D_800AF570) {
    case 0:
        x = TIMER;
        *(volatile s32 *)&D_800AF630 = 0x80;
        if (x >= 16) {
            x = 15;
        }
        if (D_800AF578 < 16) {
            D_800AF630 = Gfx_ScaleColor(D_800AF630, D_800AF578 << 8);
        }
        x = (x * 511) / 15;
        p0.x = 0;
        p0.y = 100;
        p1.x = x;
        p1.y = 100;
        Gfx_DrawLineG2(&p0, &p1, D_800AF630, D_800AF630, 1000, 0);
        p0.x = 0;
        p0.y = 140;
        p1.x = x;
        p1.y = 140;
        Gfx_DrawLineG2(&p0, &p1, D_800AF630, D_800AF630, 1000, 0);
        x = TIMER * 17;
        p0.x = 222;
        p0.y = 0;
        p1.x = 222;
        p1.y = x;
        Gfx_DrawLineG2(&p0, &p1, D_800AF630, D_800AF630, 1000, 0);
        p0.x = 297;
        p0.y = 0;
        p1.x = 297;
        p1.y = x;
        Gfx_DrawLineG2(&p0, &p1, D_800AF630, D_800AF630, 1000, 0);
        if (MODEL != 0 && TIMER >= 4) {
            saved = D_8005C9C0[MODEL].state;
            if (g_FrameCounter & 4) {
                D_8005C9C0[MODEL].state = 1;
            }
            *(volatile s32 *)&D_80056964 = 0x454545;
            D_8005697C = 1;
            x = TIMER - 3;
            if (x < 8) {
                D_80056964 = Gfx_ScaleColor(D_80056964, x << 9);
            }
            Math_SetIdentityMatrix(D_80059870);
            Model_DrawAt(MODEL, &pos, D_80059870, -2, 1, 0, 1);
            D_80056964 = 0;
            D_8005697C = 0;
            if (g_FrameCounter & 4) {
                D_8005C9C0[MODEL].state = 2;
            }
            D_8005C9C0[MODEL].state = saved;
        }
        TIMER++;
        D_800AF578 = D_800AF578 - 1;
        if (D_800AF578 <= 0) {
            Snd_Play(0xAF, 15);
            D_800AF524[21] = 0;
            D_800AF524[19] = 1;
            TIMER = 0;
            D_800AF58C = 0;
            D_800AF590 = 0;
            D_800AF594 = 0;
            D_800AF57C = ((0x3A0 - D_800AF538) << 8) / 30;
            D_800AF580 = ((0xCA - D_800AF53C) << 8) / 30;
            D_800AF584 = ((0x1FD6 - D_800AF540) << 8) / 30;
            D_800AF59C = -D_800AF514 / 30;
            D_800AF5A0 = (0x4D600 - D_800AF524[-3]) / 30;
            D_800AF5A4 = -D_800AF524[-2] / 30;
        }
        break;
    case 1:
        if (MODEL != 0 && TIMER < 3) {
            *(volatile s32 *)&D_80056964 = 0x454545;
            D_80056964 = Gfx_ScaleColor(D_80056964, 0x1000 - (TIMER << 12) / 3);
            D_8005697C = 1;
            Math_SetIdentityMatrix(D_80059870);
            Model_DrawAt(MODEL, &pos, D_80059870, -2, 1, 0, 1);
            D_80056964 = 0;
            D_8005697C = 0;
        }
        if (TIMER < 30) {
            D_800AF58C += D_800AF57C;
            D_800AF590 += D_800AF580;
            D_800AF594 += D_800AF584;
            D_800AF538 = (D_800AF58C >> 8) + 0x3A0;
            D_800AF53C = (D_800AF590 >> 8) + 0x12E;
            D_800AF540 = (D_800AF594 >> 8) + 0xF848;
            D_800AF514 += D_800AF59C;
            D_800AF518 = D_800AF518 + D_800AF5A0;
            D_800AF51C = D_800AF51C + D_800AF5A4;
        }
        if (++TIMER >= 30) {
            t = 28;
            D_800AF570 = 2;
            D_800AF524[33] = 1;
            TIMER = t;
            D_800AF584 = (D_800AF528.v + 500) / t;
            D_800AF528.v = -1000;
        }
        break;
    case 2:
        D_800AF524[1] += D_800AF584;
        if (--D_800AF574 <= 0) {
            D_800AF570 = 3;
            D_800AF5B4 = 40;
            D_800AF5AC = 0;
            D_800AF5B0 = 0x600;
            D_800AF60C = 0;
        }
        break;
    case 3:
        if (D_800AF524[34] < D_800AF5B0) {
            D_800AF524[34] += D_800AF5B4;
            if (D_800AF524[34] > D_800AF5B0) {
                D_800AF524[34] = D_800AF5B0;
            }
        }
        D_800AF524[-2] -= D_800AF5AC;
        D_800AF60C++;
        break;
    case 4:
        D_800AF5B8 = 0x1C4540;
        D_800AF5B8 = Gfx_ScaleColor(0x1C4540, (D_800AF524[21] << 12) / 15);
        D_800AF51C -= D_800AF5AC;
        if (--D_800AF524[21] <= 0) {
            D_800AF570 = 6;
            D_800AF524[21] = 45;
            D_800AF620 = 0x971C;
            D_800AF524[33] = 0;
            D_800AF524[62] = 0;
            D_800AF618 = 0x192F;
            D_800AF5A0 = (0x80000 - D_800AF518) / 45;
        }
        break;
    case 6:
        D_800AF524[-3] += D_800AF5A0;
        if (D_800AF61C < D_800AF620) {
            D_800AF61C += D_800AF618;
            if (D_800AF61C > D_800AF620) {
                D_800AF61C = D_800AF620;
            }
        }
        D_800AF524[7] -= D_800AF61C >> 8;
        if (D_800AF578 < 12) {
            D_800AF614 = Gfx_ScaleColor(D_800AF614, (D_800AF578 << 12) / 12);
        }
        D_800AF578 = D_800AF578 - 1;
        if (D_800AF578 <= 0) {
            D_800AF570 = 5;
        }
        break;
    }
}
