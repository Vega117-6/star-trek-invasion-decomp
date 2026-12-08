#include "common.h"
/** Hud_UpdateControlIcon @ 0x8008F11C (GAME.OVL) [confirmed]
 * Callback: character = byte 0x80115f30[scheme 8005bd2c*10 + index +0x54] in 8005bbe8, font 2, Text_Draw at
 * obj+0x14/+0x18 (glyphs 0x85..0x89 shifted by -5,-6), fade in first 16 and last 16 frames; at end of duration
 * +0xB8 calls obj+0x4C.
 */

s32 Gfx_ScaleColor(s32, s32);
void Text_Draw(u8 *, s16, s16);
void Text_SetColor(s32);
void Text_SetFont(s32);
extern u8 D_8005BBE8;
extern u8 D_8005BBE9;
extern s16 D_8005BD2C;
extern u8 D_80115F30[][10];

void Hud_UpdateControlIcon(u8 *arg0) {
    volatile s32 color;
    s16 x;
    s16 y;
    s32 value;
    s16 code;
    u8 t;
    s32 remaining;

    color = 0x808080;
    t = D_80115F30[D_8005BD2C][*(s32 *)(arg0 + 0x54)];
    D_8005BBE9 = 0;
    D_8005BBE8 = t;
    code = t;
    x = *(s32 *)(arg0 + 0x14);
    y = *(s32 *)(arg0 + 0x18);
    if (code < 0x8A) {
        if (code >= 0x85) {
            x = *(s32 *)(arg0 + 0x14) - 5;
            y = *(s32 *)(arg0 + 0x18) - 6;
        }
    }
    value = *(s32 *)(arg0 + 0x58) + 1;
    *(s32 *)(arg0 + 0x58) = value;
    if (value < 0x10) {
        color = Gfx_ScaleColor(color, value << 8);
    } else {
        value = *(s32 *)(arg0 + 0xB8);
        if (value < 0x10) {
            color = Gfx_ScaleColor(color, value << 8);
        }
    }
    Text_SetFont(2);
    Text_SetColor(color);
    Text_Draw(&D_8005BBE8, x, y);
    remaining = *(s32 *)(arg0 + 0xB8) - 1;
    *(s32 *)(arg0 + 0xB8) = remaining;
    if (remaining <= 0) {
        (*(void (**)(void *))(arg0 + 0x4C))(arg0);
    }
}
