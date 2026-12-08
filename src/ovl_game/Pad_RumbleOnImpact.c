#include "common.h"
/** Pad_RumbleOnImpact @ 0x800B9A98 (GAME.OVL) [confirmed]
 * Read: at most every 16 frames per player calls Pad_SetVibration with intensity speed*255/max speed of the
 * class (cap 0xFF), duration 15.
 */

typedef struct { u8 pad[0x1A]; u8 type; } ObjInfo;
typedef struct { u8 pad[0x10]; s32 power; u8 rest[0x30]; } Weapon;
typedef struct { s32 pad[0x14]; ObjInfo *info; } ObjDef;
typedef struct { ObjDef *def; } Obj;
extern s32 D_80115ED4;
extern s32 D_800569BC;
extern s32 D_80116D98[];
extern Weapon *D_8011C2FC;
s32 Obj_GetSpeed(Obj *o);
void Pad_SetVibration(s32 pad, s32 a, s16 b, s32 c);

void Pad_RumbleOnImpact(Obj *obj) {
    s32 pad = (obj != (Obj *)D_80115ED4);
    Weapon *w;
    s32 v;
    if (D_800569BC - D_80116D98[pad] >= 16) {
        w = D_8011C2FC + obj->def->info->type;
        v = (Obj_GetSpeed(obj) * 255) / (w->power >> 8);
        if (v > 255) {
            v = 255;
        }
        Pad_SetVibration(pad, 1, v, 15);
        D_80116D98[pad] = D_800569BC;
    }
}
