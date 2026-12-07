/** Hud_DrawWeapons @ 0x800F20D4 (GAME.OVL) [confirmed]
 * Primary icon from table 8011A5E0 (0x1E0 for player, 0x20 for weapon, index 8005BE32) and secondary from
 * 8011AC28 (0x294 for player, 0x2C for weapon, index 8005BE36) with atlas DAT_80056B68, color from
 * Hud_GetWeaponIconColor and fade to white via Hud_StepColorFade, ammo with sprintf (8006CE08) if flag
 * +0xC&1==0, then Hud_DrawWeaponSelectList.
 */
#include "common.h"

typedef struct HudSprite {
    u8 pad0[4];
    s16 width;
    u8 pad6[10];
} HudSprite;

typedef struct WeaponSlotA {
    u8 pad0[8];
    s32 value8;
    u8 padC[4];
    s16 sprite;
    u8 pad12[2];
    s16 color;
    u8 pad16[10];
} WeaponSlotA;

typedef struct WeaponSlotB {
    u8 pad0[8];
    s32 value8;
    s32 flags;
    s16 count;
    u8 pad12[6];
    s16 sprite;
    u8 pad1A[2];
    s16 color;
    u8 pad1E[14];
} WeaponSlotB;

typedef struct PlayerHud {
    u8 pad0[0x88];
    s16 listA;
    s16 selA;
    s16 listB;
    s16 selB;
    s16 mode;
    u8 pad92[0x1C0 - 0x92];
} PlayerHud;

extern s32 Hud_DrawSprite(HudSprite *, s32, s32, s32, s32, s32);
extern void Hud_DrawWeaponSelectList(s32, s32, s32, s32);
extern void Hud_GetWeaponIconColor(s32 *, s32 *, s32 *, s32, s32, s32);
extern s32 Hud_StepColorFade(u8 *, s32 *, s32 *, s32 *, s32, s32, s32, s32, s32, s32);
extern void Text_Draw(char *, s32, s32);
extern void Text_SetColor(s32);
extern void Text_SetFont(s32);
extern void sprintf(char *, char *, s32);
extern HudSprite *D_80056B68;
extern s16 D_80058DCC[];
extern char D_8005BBE8[];
extern PlayerHud D_8005BDA8[];
extern char D_8006CE08[];
extern s32 D_80116A1C[];
extern s32 D_80116A24[];
extern WeaponSlotA D_8011A5E0[][15];
extern WeaponSlotB D_8011AC28[][15];
extern u8 D_8011E568[];
extern s32 D_8011E5A0;
extern s32 D_8011E5A8;
extern s32 D_8011E5AC;
extern u8 D_8011E644;

void Hud_DrawWeapons(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *p;
    s32 list;
    s32 flag;
    s32 x;
    s32 r;
    s32 g;
    s32 b;
    HudSprite *sprite;
    PlayerHud *hud;
    WeaponSlotA *slotA;
    WeaponSlotB *slotB;

    if (D_8011E568[D_80058DCC[0]] == 0) {
        if (D_80116A1C[D_80058DCC[0]] == 0) {
            p = &D_80116A24[D_80058DCC[0]];
            if (*p != 0) {
                *p = 0;
                D_8011E568[D_80058DCC[0]] = 1;
            }
        } else {
            D_8011E568[D_80058DCC[0]] = 1;
        }
    }
    hud = &D_8005BDA8[D_80058DCC[0]];
    slotA = &D_8011A5E0[D_80058DCC[0]][hud->selA];
    sprite = D_80056B68 + slotA->sprite;
    Hud_GetWeaponIconColor(&r, &g, &b, slotA->color, 1, slotA->value8);
    Hud_DrawSprite(sprite, arg0, arg1, 1, (b << 16) | (g << 8) | r, 0);
    slotB = &D_8011AC28[D_80058DCC[0]][hud->selB];
    sprite = D_80056B68 + slotB->sprite;
    Hud_GetWeaponIconColor(&r, &g, &b, slotB->color, 0, slotB->value8);
    Text_SetColor(0xFF00);
    if (D_8011E568[D_80058DCC[0]] != 0) {
        if (D_8011E5AC == -1) {
            D_8011E5AC = r;
            D_8011E5A8 = g;
            D_8011E5A0 = b;
        }
        if (Hud_StepColorFade(&D_8011E644, &D_8011E5AC, &D_8011E5A8, &D_8011E5A0, r, g, b, 0xFF, 0xFF, 0xFF) != 0 && D_8011E644 == 0) {
            D_8011E568[D_80058DCC[0]] = 0;
        }
        Hud_DrawSprite(sprite, arg2, arg3, 1, (D_8011E5A0 << 16) | (D_8011E5A8 << 8) | D_8011E5AC, 0);
    } else {
        Hud_DrawSprite(sprite, arg2, arg3, 1, (b << 16) | (g << 8) | r, 0);
    }
    if (!(slotB->flags & 1)) {
        Text_SetFont(0x72);
        sprintf(D_8005BBE8, D_8006CE08, slotB->count);
        Text_Draw(D_8005BBE8, arg2 + sprite->width * 4 + 2, arg3 + 2);
    }
    if (hud->mode == 0) {
        Hud_DrawWeaponSelectList(hud->listA, 1, arg0, arg1);
    } else {
        Hud_DrawWeaponSelectList(hud->listB, 0, arg2, arg1);
    }
}
