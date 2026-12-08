#include "common.h"
/** Mission_LoadDataAndModels @ 0x800972AC (GAME.OVL) [confirmed]
 * Game_Main(80115e04=file id): Mission_LoadData, Mission_ApplyDifficulty, x6/5 on type fields if 8005c372==1,
 * Borg_InitAdaptation, collects the distinct model names into 8011c570 (excluding categories 2,4,6-8), sorts
 * them by TRK size descending and loads them with Trk_LoadByName. Does not load only models.
 */

typedef struct ShipType {
    s32 name;
    u8 pad4[6];
    s16 category;
    u8 padC[4];
    s32 f10;
    s32 f14;
    s16 f18;
    s16 f1A;
    s32 f1C;
    u8 pad20[0xD];
    u8 kind;
    u8 pad2E[0x16];
} ShipType;

typedef struct Entry {
    s32 name;
    s32 track;
} Entry;

typedef struct MissionObj {
    u8 pad[0x1A];
    u8 shipType;
    u8 pad2[9];
} MissionObj;

s32 Mission_LoadData(void);
void Mission_ApplyDifficulty(void);
void Borg_InitAdaptation(void);
void *Res_FindByName(char *name);
s32 Res_GetSize(void *res);
s32 Trk_LoadByName(char *name, s32 flag);
s32 sprintf(char *buf, char *fmt, s32 arg);

extern s32 D_80115F9C;
extern s16 D_8005C372;
extern u16 D_8011C2F8;
extern ShipType *g_ShipTypes;
extern u16 D_8011C30C;
extern MissionObj *D_8011C310;
extern s32 D_80058DC4[];
extern char D_8005BBE8[];
extern char D_8006C658[];
extern s32 D_80115FA8;
extern Entry D_8011C570[];

void Mission_LoadDataAndModels(void) {
    s16 i;
    s16 j;
    s16 found;
    ShipType *ship;
    ShipType *p;
    s32 a;
    s32 tmp;
    s16 cat;
    MissionObj *obj;
    s32 k;
    s16 t;
    s32 n;
    s32 b;

    D_80115F9C = Mission_LoadData();
    Mission_ApplyDifficulty();
if (D_8005C372 == 1) {
        n = D_8011C2F8;
        ship = g_ShipTypes;
        i = 0;
        if (n != 0) {
            do {
                t = i + 1;
                i = t;
                ship->f10 = ship->f10 * 6 / 5;
                ship->f14 = ship->f14 * 6 / 5;
                ship->f18 = ship->f18 * 6 / 5;
                ship->f1A = ship->f1A * 6 / 5;
                ship->f1C = ship->f1C * 6 / 5;
                ship++;
            } while (t < n);
        }
    }
    for (i = 0; i < D_8011C30C; i++) {
obj = &D_8011C310[i];
        ship = &g_ShipTypes[obj->shipType];
        if (ship->kind == 3 && D_80058DC4[0] == 0 && ((s16 *)D_80058DC4)[6] == 0) {
            Borg_InitAdaptation();
        }
        cat = ship->category;
        switch (cat) {
        case 2:
        case 4:
        case 6:
        case 7:
        case 8:
            continue;
        }
        found = 0;
        for (j = 0; j < D_80115FA8; j++) {
            if (D_8011C570[j].name == ship->name) {
                found = 1;
                break;
            }
        }
        if (found == 0) {
            D_8011C570[D_80115FA8].name = ship->name;
            D_80115FA8++;
        }
    }
    for (i = 0; i < D_80115FA8 - 1; i++) {
        for (j = 0; j < D_80115FA8 - 2; j++) {
            sprintf(D_8005BBE8, D_8006C658, D_8011C570[j].name);
            a = Res_GetSize(Res_FindByName(D_8005BBE8));
            sprintf(D_8005BBE8, D_8006C658, D_8011C570[j + 1].name);
            if (a < Res_GetSize(Res_FindByName(D_8005BBE8))) {
                tmp = D_8011C570[j].name;
                b = D_8011C570[j + 1].name;
                D_8011C570[j + 1].name = tmp;
                D_8011C570[j].name = b;
            }
        }
    }
    for (i = 0; i < D_80115FA8; i++) {
        sprintf(D_8005BBE8, D_8006C658, D_8011C570[i].name);
        D_8011C570[i].track = Trk_LoadByName(D_8005BBE8, 1);
    }
}
