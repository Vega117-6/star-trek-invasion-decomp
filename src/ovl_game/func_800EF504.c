/** Hud_SelectLayout @ 0x800EF504 (GAME.OVL) [confirmed]
 * Layout index in table 80119260 (stride 0x20): 7 if 80058DCA==2 (also looks up Hud_FindShipInfo for the two
 * names), 4 if the ship byte +0x2D==1, 3 if category +10==0xD (turret), otherwise 1 if the name contains '2' and
 * 2 if it contains '3' (0 default); saves entry in 8011E5E4 and color in 8011E5F4 (+0x303030 if 8011E56A==0);
 * caller Mission_PostLoadInit.
 */
#include "common.h"

typedef struct HudEntry {
    u8 pad0[4];
    char *name;
    u8 pad8[2];
    s16 kind;
    u8 padC[0x21];
    u8 mode;
    u8 pad2E[0x12];
    u8 pad40[4];
} HudEntry;
typedef struct HudPlayer { u8 pad[0xC8]; s16 entryIndex; } HudPlayer;
typedef struct HudLayout { u8 pad[0x1C]; s32 color; } HudLayout;

extern HudPlayer **D_80115ED4;
extern HudPlayer **D_80115ED8;
extern HudEntry *D_8011C2FC;
extern s16 D_80058DCA;
extern HudLayout D_80119260[];
extern HudLayout *D_8011E5E4;
extern s32 D_8011E5F4;
extern u8 D_8011E56A;
extern s32 D_8011E638;
extern s32 D_8011E63C;

extern char *strchr(char *s, s32 c);
extern s32 Hud_FindShipInfo(char *name);

void Hud_SelectLayout(void) {
    HudEntry *e;
    s32 layout;
    HudLayout *l;
    s32 c;

    e = &D_8011C2FC[(*D_80115ED4)->entryIndex];
    layout = 0;
    if (D_80058DCA != 2) {
        if (e->mode == 1) {
            layout = 4;
        } else if (e->kind == 13) {
            layout = 3;
        } else {
            strchr(e->name, '1');
            if (strchr(e->name, '2')) {
                layout = 1;
            }
            if (strchr(e->name, '3')) {
                layout = 2;
            }
        }
    } else {
        s32 a = Hud_FindShipInfo(e->name);
        layout = 7;
        e = &D_8011C2FC[(*D_80115ED8)->entryIndex];
        D_8011E638 = a;
        D_8011E63C = Hud_FindShipInfo(e->name);
    }
    l = &D_80119260[layout];
    c = l->color;
    D_8011E5E4 = l;
    D_8011E5F4 = c;
    if (D_8011E56A == 0) {
        D_8011E5F4 = c + 0x303030;
    }
}
