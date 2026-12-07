/** Hud_DrawShipNameLabel @ 0x800853D4 (GAME.OVL) [confirmed]
 * Cam_ProjectObjectToScreen: if visible ext+0x14b rises up to 0x20, otherwise falls (alpha=*0xff>>5), font 0x72
 * and Text_Draw of the class name (*(ext+0x50)+4) at (x, y+6); called by Player_Update.
 */
#include "common.h"

typedef struct {
    s16 x;
    s16 y;
} ScreenPos;

typedef struct {
    u8 pad0[4];
    char *name;
} ShipInfo;

typedef struct {
    u8 pad0[0x50];
    ShipInfo *info;
    u8 pad54[0x14B - 0x54];
    u8 labelFade;
} Ship;

typedef struct {
    Ship *ship;
} ShipObject;

extern s32 Cam_ProjectObjectToScreen(ShipObject *obj, ScreenPos *out);
extern void Text_SetFont(s32 font);
extern void Text_SetColor(s32 color);
extern void Text_Draw(char *text, s32 x, s32 y);

void Hud_DrawShipNameLabel(ShipObject *obj) {
    ScreenPos pos;

    if (Cam_ProjectObjectToScreen(obj, &pos) == 0) {
        if (obj->ship->labelFade != 0) {
            obj->ship->labelFade--;
        }
    } else {
        if (obj->ship->labelFade < 0x20) {
            obj->ship->labelFade++;
        }
    }
    Text_SetFont(0x72);
    Text_SetColor((obj->ship->labelFade * 255) >> 5);
    Text_Draw(obj->ship->info->name, pos.x, pos.y + 6);
}
