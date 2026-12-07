/** Script_UpdateControlSchemeText @ 0x800A5070 (GAME.OVL) [confirmed]
 * Callback: text +0x58 if 0x8005bd2c[player +0x5c]==4, otherwise +0x54; Text_SetFont(2), Text_Draw(text, x
 * +0x68, y 0x2b) with fade (32 frames in, last 30 out); counts down only with DAT_80058dcc==0 and at the end
 * calls +0x4c.
 */
#include "common.h"

s32 Gfx_ScaleColor(s32, s32);
void Text_Draw(s32, s32, s32);
void Text_SetColor(s32);
void Text_SetFont(s32);
extern s16 D_80058DCC;
extern s16 D_8005BD2C[];

void Script_UpdateControlSchemeText(void *arg0) {
    volatile s32 color;
    volatile s32 *cnt;
    s32 var_s2;
    u8 *sub;
    s32 temp;
    s32 remaining;

    sub = (u8 *)arg0 + 0x54;
    if (D_8005BD2C[*(s32 *)((u8 *)arg0 + 0x5C)] == 4) {
        var_s2 = *(s32 *)((u8 *)arg0 + 0x58);
    } else {
        var_s2 = *(s32 *)((u8 *)arg0 + 0x54);
    }
    cnt = (s32 *)(sub + 0x10);
    *cnt += 1;
    temp = *cnt;
    color = 0xA000;
    if (temp < 0x20) {
        color = Gfx_ScaleColor(0xA000, temp << 7);
    } else {
        temp = *(s32 *)(sub + 0xC);
        if (temp < 0x1F) {
            color = Gfx_ScaleColor(0xA000, temp << 7);
        }
    }
    Text_SetFont(2);
    Text_SetColor(color);
    Text_Draw(var_s2, *(s32 *)(sub + 0x14), 0x2B);
    if (D_80058DCC == 0) {
        remaining = *(s32 *)(sub + 0xC) - 1;
        *(s32 *)(sub + 0xC) = remaining;
        if (remaining <= 0) {
            (*(void (**)(void *))((u8 *)arg0 + 0x4C))(arg0);
        }
    }
}
