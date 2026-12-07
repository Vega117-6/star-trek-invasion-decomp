/** Hud_DrawTargetHealthBars @ 0x800F4FC8 (GAME.OVL) [confirmed]
 * With obj+0xFC bit 0x10000000 off: grey hull bar (obj+0x3C over max from table 0x8011C2FC+type*0x44 +0xE or
 * ext+0x190, width 12 or 36) at (+0xF,-9) from the given point and red shield bar 0xA00000 (obj+0x38 over max
 * +0xC or ext+0x18C) below it; uses Gfx_DrawRectF4.
 */
#include "common.h"

typedef struct ShipType {
    u8 pad0[0xC];
    s16 maxHull;
    s16 maxShield;
    u8 pad10[0x44 - 0x10];
} ShipType;

typedef struct ShipDef {
    u8 pad0[0x1A];
    u8 typeIndex;
} ShipDef;

typedef struct Ship {
    u8 pad0[0x4];
    struct Ship *self;
} Ship;

typedef struct Unit {
    struct Owner *owner;
    u8 pad4[0x38 - 4];
    s32 shield;
    s32 hull;
    u8 pad40[0xFC - 0x40];
    s32 flags;
    u8 pad100[4];
    s32 flags2;
} Unit;

typedef struct Owner {
    u8 pad0[0x50];
    ShipDef *def;
    u8 pad54[0x18C - 0x54];
    s32 hullOverride;
    s32 shieldOverride;
} Owner;

typedef struct Target {
    u8 pad0[0x18];
    Unit *unit;
} Target;

extern ShipType *D_8011C2FC;
extern s32 D_80056B1C;
void Gfx_DrawRectF4();

void Hud_DrawTargetHealthBars(Target *target, s32 color, u16 *pos) {
    s32 hullW;
    s32 shieldMax;
    s32 hullMax;
    s32 shieldW;
    s16 xy[2];
    s32 flags;
    s32 hull;
    s32 shield;
    Owner *owner;
    ShipType *type;

    flags = target->unit->flags;
    if (!(flags & 0x10000000)) {
        hullW = 0xC;
        if (target->unit->flags2 & 8) {
            hullW = 0x24;
        }
        owner = target->unit->owner;
        type = &D_8011C2FC[owner->def->typeIndex];
        if (flags & 0x80000) {
            shieldMax = owner->hullOverride;
            hullMax = owner->shieldOverride;
        } else {
            shieldMax = type->maxHull;
            hullMax = type->maxShield;
        }
        hull = target->unit->hull;
        hullW = hull * hullW / hullMax;
        if (hull != 0) {
            if (hullW == 0) {
                hullW = 1;
            }
        }
        xy[0] = pos[0] + 0xF;
        xy[1] = pos[1] - 9;
        color &= 0xFF;
        Gfx_DrawRectF4(xy[0], xy[1], hullW, 3, color, 1, D_80056B1C);
        if (shieldMax != 0) {
            shield = target->unit->shield;
            shieldW = shield * 0xC / shieldMax;
            if (shield != 0) {
                if (shieldW == 0) {
                    shieldW = 1;
                }
            }
            Gfx_DrawRectF4(xy[0] + hullW, xy[1], shieldW, 3, 0xA00000, 1, D_80056B1C);
        }
    }
}
