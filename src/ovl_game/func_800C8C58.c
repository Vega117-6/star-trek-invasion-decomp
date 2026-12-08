#include "common.h"
/** Versus_SpawnPlayerShips @ 0x800C8C58 (GAME.OVL) [confirmed]
 * Read: for each player sprintf('TRK\%s.TRK') to find the chosen ship (0x8005BD34), Mission_SpawnPlayer and
 * Versus_PlacePlayerShip(p); called by Game_Main.
 */

typedef struct VsShip {
    u8 pad0[0x40];
    s32 speed;
    s32 speedPrev;
    u8 pad48[0xB0];
    s32 health;
} VsShip;

typedef struct VsEntry {
    u8 pad0[0x1A];
    u8 shipId;
    u8 pad1B;
    VsShip *ship;
    u8 pad20[4];
} VsEntry;

typedef struct VsDef {
    char *name;
    u8 pad4[0x29];
    u8 role;
    u8 pad2E[0x16];
} VsDef;

typedef struct VsCloak {
    u8 pad[0x1C0];
} VsCloak;

typedef struct VsObj {
    u8 pad[0x4C];
    void *killFn;
} VsObj;

extern s16 D_80058DCA;
extern char D_8005BBE8[];
extern s32 D_8005BD34[];
extern VsCloak D_8005BDA8[];
extern char D_8006CC38[];
extern VsObj *D_80115ED4;
extern VsObj *D_80115ED8;
extern u16 D_8011C30C;
extern VsEntry *D_8011C310;
extern VsDef *D_8011C2FC;
extern VsEntry *D_8011DAD0[];

extern s32 sprintf(char *buf, char *fmt, ...);
extern s32 Res_FindByName(char *name);
extern void Mission_SpawnPlayer(VsEntry *entry);
extern void Cloak_Start(VsShip *ship, void *cloak, s32 a, s32 b);
extern void Obj_Destroy(void);
extern void Versus_PlacePlayerShip(VsObj *obj, s32 slot);

void Versus_SpawnPlayerShips(void) {
    s32 k;
    u16 i;
    VsEntry *e;
    VsDef *def;

    D_80058DCA = 0;
    for (k = 0; k < 2; k++) {
        e = D_8011C310;
        for (i = 0; i < D_8011C30C; i++, e++) {
            def = D_8011C2FC;
            def += e->shipId;
            sprintf(D_8005BBE8, D_8006CC38, def->name);
            if (Res_FindByName(D_8005BBE8) == D_8005BD34[k]) {
                e->ship = 0;
                Mission_SpawnPlayer(e);
                e->ship->health = 0x5DC;
                e->ship->speedPrev = e->ship->speed;
                Cloak_Start(e->ship, &D_8005BDA8[k], 1, 1);
                break;
            }
        }
    }
    D_80115ED4->killFn = Obj_Destroy;
    D_80115ED8->killFn = Obj_Destroy;
    Versus_PlacePlayerShip(D_80115ED4, 0);
    Versus_PlacePlayerShip(D_80115ED8, 1);
    e = D_8011C310;
    for (i = 0; i < D_8011C30C; i++, e++) {
        switch (D_8011C2FC[e->shipId].role) {
        case 3:
            D_8011DAD0[0] = e;
            break;
        case 2:
            D_8011DAD0[1] = e;
            break;
        case 4:
            D_8011DAD0[2] = e;
            break;
        }
    }
}
