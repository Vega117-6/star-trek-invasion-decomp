/** Mission_LoadExtraModels @ 0x8006FD28 (GAME.OVL) [confirmed]
 * Game_Main after Mission_LoadModels. Trk_LoadByIndex: 0x53 always; for each object 0x48 if type flag
 * +0x24&0x20000, 0x49 if &0x100000, 0x47/0x17e/0x54/0x19a/0x193 by model name; 0x88..0x8d always (cache
 * 8011a188..8011a1aa). Bug: tests 8011a198 but stores to 8011a19a.
 */
#include "common.h"

typedef struct ShipType {
    char *name;
    u8 pad4[0x20];
    u32 flags;
    u8 pad28[0x1C];
} ShipType;

typedef struct MissionShip {
    u8 pad0[0x1A];
    u8 type;
    u8 pad1B[9];
} MissionShip;

s16 Trk_LoadByIndex(s32 index, s32 flag);
s32 strcmp(char *a, char *b);
extern char D_8006C4A4[];
extern char D_8006C4AC[];
extern char D_8006C4B4[];
extern char D_8006C4BC[];
extern char D_8006C4C4[];
extern s16 D_8011A188;
extern s16 D_8011A190[];
extern s16 D_8011A1A0;
extern s16 D_8011A1A2;
extern s16 D_8011A1A4;
extern s16 D_8011A1A6;
extern s16 D_8011A1A8;
extern s16 D_8011A1AA;
extern u16 D_8011C30C;
extern MissionShip *D_8011C310;
extern ShipType *g_ShipTypes;

void Mission_LoadExtraModels(void) {
    s32 i;
    ShipType *t;
    MissionShip *m;

    if (D_8011A190[0] == 0) {
        D_8011A190[0] = Trk_LoadByIndex(0x53, 1);
    }
    for (i = 0; i < D_8011C30C; i++) {
        m = D_8011C310 + i;
        t = &g_ShipTypes[m->type];
        if (D_8011A188 == 0 && (t->flags & 0x20000)) {
            D_8011A188 = Trk_LoadByIndex(0x48, 1);
        }
        if (D_8011A190[-3] == 0 && (t->flags & 0x100000)) {
            D_8011A190[-3] = Trk_LoadByIndex(0x49, 1);
        }
        if (D_8011A190[-1] == 0 && strcmp(t->name, D_8006C4A4) == 0) {
            D_8011A190[-1] = Trk_LoadByIndex(0x47, 1);
        }
        if (D_8011A190[6] == 0 && strcmp(t->name, D_8006C4AC) == 0) {
            D_8011A190[6] = Trk_LoadByIndex(0x17E, 1);
        }
        if (D_8011A190[14] == 0 && strcmp(t->name, D_8006C4B4) == 0) {
            D_8011A190[14] = Trk_LoadByIndex(0x54, 1);
        }
        if (D_8011A190[4] == 0 && strcmp(t->name, D_8006C4BC) == 0) {
            D_8011A190[5] = Trk_LoadByIndex(0x19A, 1);
        }
        if (D_8011A190[7] == 0 && strcmp(t->name, D_8006C4C4) == 0) {
            D_8011A190[7] = Trk_LoadByIndex(0x193, 1);
        }
    }
    D_8011A1A0 = Trk_LoadByIndex(0x88, 1);
    D_8011A1A2 = Trk_LoadByIndex(0x89, 1);
    D_8011A1A4 = Trk_LoadByIndex(0x8A, 1);
    D_8011A1A6 = Trk_LoadByIndex(0x8B, 1);
    D_8011A1A8 = Trk_LoadByIndex(0x8C, 1);
    D_8011A1AA = Trk_LoadByIndex(0x8D, 1);
}
