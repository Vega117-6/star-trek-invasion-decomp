/** Hud_DrawProgressCounter @ 0x80092D68 (GAME.OVL) [confirmed]
 * Font 2, color 0x808080, sprintf '%d/%d' (8006c620) of the count (80059040 if +0x60==0, otherwise
 * *(8011c294)+4) over the total +0x54, Text_Draw at (+0x58,+0x5c).
 */
#include "common.h"

extern s16 D_80059040;
extern void *D_8011C294;
extern s32 D_8005BBE8;
extern s32 D_8006C620;
extern void Text_SetFont(s32);
extern void Text_SetColor(s32);
extern void Text_Draw(char *, s32, s32);
extern s32 sprintf(char *, char *, s32, s32);

void Hud_DrawProgressCounter(void *arg0) {
    s32 value;
    s32 count;

    Text_SetFont(2);
    Text_SetColor(0x808080);
    if (*(s32 *)((u8 *)arg0 + 0x60) == 0) {
        value = D_80059040;
        count = *(s32 *)((u8 *)arg0 + 0x54);
    } else {
        count = *(s32 *)((u8 *)arg0 + 0x54);
        value = *(s32 *)((u8 *)D_8011C294 + 4);
    }
    sprintf((char *)&D_8005BBE8, (char *)&D_8006C620, value, count);
    Text_Draw((char *)&D_8005BBE8, *(s32 *)((u8 *)arg0 + 0x58), *(s32 *)((u8 *)arg0 + 0x5C));
}
