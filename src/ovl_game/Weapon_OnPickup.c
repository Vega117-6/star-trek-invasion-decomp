#include "common.h"
/** Weapon_OnPickup @ 0x8009525C (GAME.OVL) [confirmed]
 * Uses the strings 'WEAPON PICKUP' and '%s: %s' with the weapon name, adds the weapon's type flags (+0x24 of
 * table 0x8011c2fc) to the player and rebuilds the lists with Weapon_BuildPrimaryList/Weapon_BuildSecondaryList.
 */

typedef struct WpInner {
    u8 pad[0x1A];
    u8 shipId;
} WpInner;

typedef struct WpMid {
    u8 pad[0x50];
    WpInner *inner;
} WpMid;

typedef struct WpObj {
    WpMid *mid;
    u8 pad4[0x44];
    void *updateFn;
    u8 pad4C[0x6C];
    s32 timer;
} WpObj;

typedef struct WpDef {
    u8 pad[0x24];
    u32 mask;
    u8 pad28[0x1C];
} WpDef;

typedef struct WpPlayer {
    u8 pad[0x1A8];
    u32 owned;
} WpPlayer;

extern s16 D_80058DCA;
extern WpObj *D_80115ED4;
extern WpDef *D_8011C2FC;
extern WpPlayer D_8005BDA8;
extern WpPlayer D_8005BF68;
extern s16 D_8005BE30;
extern s16 D_8005BE34;
extern s16 D_8005BFF0;
extern s16 D_8005BFF4;
extern u8 D_8011A5E0[];
extern u8 D_8011A7C0[];
extern u8 D_8011AC28[];
extern u8 D_8011AEBC[];
extern s32 D_8004F7D4[];
extern char D_8011C1C8[];
extern char D_8006C628[];

extern void Voice_Queue(s32 id);
extern void Ship_StartVanish(WpObj *obj);
extern s16 Weapon_MaskToIndex(u32 mask);
extern s32 sprintf(char *buf, char *fmt, ...);
extern void Hud_ShowMessage(char *msg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void Weapon_BuildPrimaryList(WpDef *def, void *list, u32 mask, WpPlayer *player);
extern void Weapon_BuildSecondaryList(WpDef *def, void *list, u32 mask, WpPlayer *player);
extern void Pickup_UpdateDespawnCountdown(void);

void Weapon_OnPickup(WpObj *player, WpObj *pickup) {
    WpDef *def;
    u32 mask;
    u8 notLocal;
    WpPlayer *pl;
    u8 *primary;
    u8 *secondary;
    s16 idx;

    if (D_80058DCA == 1) {
        Voice_Queue(0x2EA);
    }
    notLocal = player != D_80115ED4;
    Ship_StartVanish(pickup);
    def = D_8011C2FC + pickup->mid->inner->shipId;
    mask = def->mask;
    if (player == D_80115ED4) {
        pl = &D_8005BDA8;
        primary = D_8011A5E0 + D_8005BE30 * 32;
        secondary = D_8011AC28 + D_8005BE34 * 44;
    } else {
        pl = &D_8005BF68;
        primary = D_8011A7C0 + D_8005BFF0 * 32;
        secondary = D_8011AEBC + D_8005BFF4 * 44;
    }
    pl->owned |= mask;
    idx = Weapon_MaskToIndex(mask);
    sprintf(D_8011C1C8, D_8006C628, D_8004F7D4[0], D_8004F7D4[idx - 55]);
    Hud_ShowMessage(D_8011C1C8, 0, 1, 30, 160, 1, notLocal);
    def = D_8011C2FC + player->mid->inner->shipId;
    Weapon_BuildPrimaryList(def, primary, mask, pl);
    Weapon_BuildSecondaryList(def, secondary, mask, pl);
    pickup->updateFn = Pickup_UpdateDespawnCountdown;
    pickup->timer = 90;
}
