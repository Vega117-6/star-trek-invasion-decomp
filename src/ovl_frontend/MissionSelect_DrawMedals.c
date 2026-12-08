#include "common.h"
/** MissionSelect_DrawMedals @ 0x8008D9BC (FRONTEND.OVL) [confirmed]
 * Partly read: for 5 missions (0x80074D3C) draws an icon with Gfx_AddSprite, filled if the bit (mission-0xD9) is
 * set in 0x8005BD7C, highlighted for the selected one (0x800ABF4C); called from MissionSelect_Update.
 */

typedef struct MedalIds {
    s32 v[5];
} MedalIds;

typedef struct Sprite {
    u8 pad00[0xC];
    s16 width;
    s16 pad0E;
} Sprite;

typedef struct SelectState {
    s32 selected;
    u8 pad04[0x36A4];
    s32 fade[3];
} SelectState;

extern s32 D_800AF5F4[];
extern MedalIds D_80074D3C;
extern MedalIds D_80074D50;
extern Sprite *D_80056B68;
extern s32 D_8005BD7C;

void Color_StepFade(s32 *);
void Gfx_AddSprite(Sprite *, s32, s32, s32, s32, s32);

void MissionSelect_DrawMedals(s32 x, s32 y) {
    MedalIds ids = D_80074D3C;
    MedalIds offs = D_80074D50;
    s32 *p;
    s32 i;
    s32 sel;
    s32 color;
    Sprite *spr;
    s32 one;
    s32 t;

    Color_StepFade(D_800AF5F4);
    one = 1;
    spr = D_80056B68 + 0x81;
    for (i = 0; i < 5; i++) {
        sel = ids.v[i] - 0xD9;
        if (D_8005BD7C & (one << sel)) {
            spr++;
        }
        if (D_800AF5F4[-0x36A8 / 4] == sel) {
            color = (D_800AF5F4[0] >> 9) + ((D_800AF5F4[1] >> 9) << 8) + ((D_800AF5F4[2] >> 9) << 16);
        } else {
            color = 0x808080;
        }
        Gfx_AddSprite(spr, x, y + offs.v[i], color, 0, 0);
        t = x + 4;
        x = t + spr->width;
        if (D_8005BD7C & (one << sel)) {
            spr++;
        } else {
            spr += 2;
        }
    }
}
