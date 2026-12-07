/** Hud_DrawShipDamage @ 0x800F12CC (GAME.OVL) [confirmed]
 * Hull and shield sprites colored: hull=ext+0x3C over the max short def+0xE (shield ext+0x38 over +0xC, or
 * ext+0x18C/0x190 if flag 0x80000), color (0xFF-v*0x98/max, v*0x71/max, v*0x7C/max); below 1/4 uses
 * Hud_StepAlertPulse with the color table param_4 (80119360), crops the sprite with ext+0x120; caller Hud_Draw.
 */
#include "common.h"

typedef struct HudShip {
    void *info;
    u8 pad0[0x34];
    s32 maxHullB;
    s32 maxHullA;
    u8 pad1[0xB6];
    s16 fadeFlag;
    u8 pad2[4];
    s32 flags;
} HudShip;

typedef struct HudCamera {
    u8 pad[4];
    HudShip *ship;
} HudCamera;

typedef struct HudShipInfo {
    u8 pad[0x18C];
    s32 maxA;
    s32 maxB;
} HudShipInfo;

typedef struct HudObj {
    u8 pad0[0xC];
    s16 maxA;
    s16 maxB;
} HudObj;

typedef struct HudOffsets {
    u8 pad0[4];
    u8 spriteA;
    u8 spriteB;
    u8 spriteC;
    u8 pad1[5];
    s8 offX;
    s8 offY;
    s8 extraX;
    s8 extraY;
} HudOffsets;

typedef struct HudLayout {
    s16 spriteA;
    s16 spriteB;
    s16 spriteC;
    u8 pad0[0xA];
    s8 baseX;
    s8 baseY;
    s8 offX;
    s8 offY;
    s8 offX2;
    s8 offY2;
} HudLayout;

s32 Hud_DrawSprite(void *, s32, s32, s32, s32, s32);
void Hud_StepAlertPulse(void *, s32 *, s32 *, s32 *);
void Hud_StepColorFade(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern HudCamera *g_CurrentCamera;
extern s16 D_80058DCC[];
extern u8 D_8005BDA8[];
extern s32 D_8011E5B8[];
extern s32 D_8011E5C0[];
extern s32 D_8011E5D0[];
extern HudLayout *D_8011E5E4;
extern u8 *D_8011E61C;
extern u8 D_8011E646[];
extern u8 D_8011E648[];

void Hud_DrawShipDamage(HudObj *obj, s32 x, s32 y, u8 *colors, HudOffsets *ext) {
    s32 sp28, sp2C, sp30;
    s32 posX, posY;
    u8 *stats;
    s32 extraY;
    s32 spriteBack, spriteFront;
    s32 offX, offY;
    s32 extraX;
    s32 a, b;
    s32 maxB, maxA;
    s32 cur;
    u8 *sprite;
    s32 savedW;
    s16 newW;
    s32 consumed;
    s32 idx;
    s32 ca, cb, cc;
    u8 *spriteA;
    u8 *spriteC;
    s32 flag;
    s32 finalX, finalY;

    posX = x;
    posY = y;
    stats = D_8005BDA8 + D_80058DCC[0] * 0x1C0;
    if (g_CurrentCamera->ship->flags & 0x80000) {
        maxB = ((HudShipInfo *)g_CurrentCamera->ship->info)->maxA;
        maxA = ((HudShipInfo *)g_CurrentCamera->ship->info)->maxB;
    } else {
        maxB = obj->maxA;
        maxA = obj->maxB;
    }
    if (ext != 0) {
        spriteBack = ext->spriteA;
        idx = ext->spriteB;
        spriteFront = ext->spriteC;
        offX = ext->offX;
        offY = ext->offY;
        a = ext->extraX;
        b = ext->extraY;
        extraX = 6;
        extraY = 2;
    } else {
        offX = 0;
        offY = 0;
        extraY = 0;
        a = 0;
        b = 0;
        extraX = 0;
        spriteBack = D_8011E5E4->spriteA;
        idx = D_8011E5E4->spriteB;
        spriteFront = D_8011E5E4->spriteC;
    }
    if (idx != -1) {
        sprite = D_8011E61C + idx * 0x10;
        Hud_DrawSprite(sprite, posX + D_8011E5E4->offX + D_8011E5E4->offX2 + a + extraX,
                       posY + D_8011E5E4->offY + D_8011E5E4->offY2 + b + extraY, 1, 0x808080, 0);
        if (ext != 0) {
            savedW = *(s16 *)(sprite + 6);
            newW = (savedW * *(s32 *)(stats + 0x120)) / 65280;
            *(s16 *)(sprite + 6) = newW;
            consumed = savedW - newW;
            *(u16 *)(sprite + 2) += consumed;
            if (*(s16 *)(sprite + 6) != 0) {
                Hud_DrawSprite(sprite, posX + D_8011E5E4->offX + D_8011E5E4->offX2 + a + extraX,
                               posY + D_8011E5E4->offY + D_8011E5E4->offY2 + b + consumed + extraY, 1,
                               0xFFFFFF, 0);
            }
            *(s16 *)(sprite + 6) = savedW;
            *(u16 *)(sprite + 2) -= consumed;
        }
    }
    cur = g_CurrentCamera->ship->maxHullA;
    sprite = D_8011E61C + spriteBack * 0x10;
    if (maxA < cur) {
        cur = maxA;
    }
    if (cur < (maxA >> 2)) {
        Hud_StepAlertPulse(colors, &sp28, &sp2C, &sp30);
    } else {
        sp28 = 0xFF - (cur * 0x98) / maxA;
        sp2C = (cur * 0x71) / maxA;
        sp30 = (cur * 0x7C) / maxA;
    }
    Hud_DrawSprite(sprite, posX + D_8011E5E4->offX + offX + extraX, posY + D_8011E5E4->offY + offY + extraY, 1,
                   (sp30 << 16) | (sp2C << 8) | sp28, 0);
    cur = g_CurrentCamera->ship->maxHullB;
    finalX = posX + D_8011E5E4->baseX;
    sprite = D_8011E61C + spriteFront * 0x10;
    finalY = posY + D_8011E5E4->baseY;
    if (maxB < cur) {
        cur = maxB;
    }
    if (cur != 0) {
        if ((cur << 8) / maxB < 0x34) {
            Hud_StepAlertPulse(colors, &sp28, &sp2C, &sp30);
        } else {
            ca = colors[0x4E];
            sp28 = ca - (cur * (ca - colors[0x4B])) / maxB;
            cb = colors[0x4F];
            sp2C = cb - (cur * (cb - colors[0x4C])) / maxB;
            cc = colors[0x50];
            sp30 = cc - (cur * (cc - colors[0x4D])) / maxB;
        }
        if (g_CurrentCamera->ship->fadeFlag != 0) {
            flag = D_8011E648[D_80058DCC[0]];
            switch (flag) {
            case 0:
                D_8011E5D0[D_80058DCC[0]] = sp28;
                D_8011E5C0[D_80058DCC[0]] = sp2C;
                D_8011E5B8[D_80058DCC[0]] = sp30;
                D_8011E646[D_80058DCC[0]] = 1;
                D_8011E648[D_80058DCC[0]]++;
                break;
            case 1:
                Hud_StepColorFade(&D_8011E646[D_80058DCC[0]], &D_8011E5D0[D_80058DCC[0]],
                                  &D_8011E5C0[D_80058DCC[0]], &D_8011E5B8[D_80058DCC[0]], 0, 0, 0, sp28, sp2C,
                                  sp30);
                if (D_8011E646[D_80058DCC[0]] == 0) {
                    D_8011E648[D_80058DCC[0]]++;
                }
                break;
            }
            sp28 = D_8011E5D0[D_80058DCC[0]];
            sp2C = D_8011E5C0[D_80058DCC[0]];
            sp30 = D_8011E5B8[D_80058DCC[0]];
        } else if (D_8011E648[D_80058DCC[0]] == 2) {
            Hud_StepColorFade(&D_8011E646[D_80058DCC[0]], &D_8011E5D0[D_80058DCC[0]],
                              &D_8011E5C0[D_80058DCC[0]], &D_8011E5B8[D_80058DCC[0]], 0, 0, 0, sp28, sp2C, sp30);
            if (D_8011E646[D_80058DCC[0]] != 0) {
                D_8011E648[D_80058DCC[0]] = 0;
            }
            sp28 = D_8011E5D0[D_80058DCC[0]];
            sp2C = D_8011E5C0[D_80058DCC[0]];
            sp30 = D_8011E5B8[D_80058DCC[0]];
        }
        Hud_DrawSprite(sprite, finalX, finalY, 1, (sp30 << 16) | (sp2C << 8) | sp28, 0);
    }
}
