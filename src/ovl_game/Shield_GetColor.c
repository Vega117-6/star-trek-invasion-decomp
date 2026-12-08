#include "common.h"
/** Shield_GetColor @ 0x800ED2D8 (GAME.OVL) [confirmed]
 * Blends the full color (rec+8..+a) and the empty color (rec+c..+e) with the current shield weight obj+0x38 over
 * the maximum (short in 8011c2fc + (model+0xc8)*0x44 + 0xc; for obj+0x100&0x2000 the maximum is the shield; for
 * the dome always full); returns 3 RGB bytes, 0 if the model is null; callers Game_Main and Shield_SpawnHit.
 */

typedef struct ShipType {
    u8 pad[0xC];
    s16 maxShield;
} ShipType;

typedef struct ShieldDef {
    u8 pad[8];
    u8 colorA[4];
    u8 colorB[4];
} ShieldDef;

extern ShieldDef *Shield_GetParams(void *);
extern ShipType *D_8011C2FC;
extern void *D_8011E544;

s32 Shield_GetColor(s32 *ship) {
    u8 color[4];
    ShieldDef *def;
    s32 cur;
    s32 max;
    s32 over;

    if (*ship == 0) {
        return 0;
    }
    def = Shield_GetParams(ship);
    cur = ship[0x38 / 4];
    if (ship[0x100 / 4] & 0x2000) {
        max = cur;
        if (max == 0) {
            max = 1;
        }
    } else {
        max = *(s16 *)((u8 *)D_8011C2FC + *(s16 *)(*ship + 0xC8) * 0x44 + 0xC);
    }
    over = max < cur;
    if (cur < 0) {
        cur = (u32)cur >> 31 >> 1;
        over = max < cur;
    }
    if (over) {
        cur = max;
    }
    if (ship == D_8011E544) {
        cur = max;
    }
    if (max != 0) {
        color[0] = def->colorA[0] * cur / max + def->colorB[0] * (max - cur) / max;
        color[1] = def->colorA[1] * cur / max + def->colorB[1] * (max - cur) / max;
        color[2] = def->colorA[2] * cur / max + def->colorB[2] * (max - cur) / max;
    } else {
        color[0] = def->colorA[0];
        color[1] = def->colorA[1];
        color[2] = def->colorA[2];
    }
    return *(s32 *)color;
}
