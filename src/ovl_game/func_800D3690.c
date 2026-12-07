/** Borg_InitLevel @ 0x800D3690 (GAME.OVL) [confirmed]
 * Allocates 0x688 bytes in g80117144 and looks up by name the mission objects 'BGTUEN', 'BGTUEX', 'BGTUCO',
 * 'BGTUCD', 'BGTUCC', 'bgdrne', 'bgsphr' (strcmp), then initializes the two tubes and state 1.
 */
#include "common.h"

typedef struct { s32 x, y, z, pad; } VECTOR;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;

typedef struct {
    u8 pad0[0x50];
    u32 flags;
} ObjSub;

typedef struct Obj {
    u8 pad0[0xC];
    s8 active;
    s8 level;
    u8 padE[6];
    VECTOR pos;
    u8 pad24[0x14];
    s32 unk38;
    u8 pad3C[4];
    void *onUpdate;
    u8 pad44[8];
    void *onDestroy;
    void *unk50;
    u8 pad54[0xA4];
    s32 unkF8;
    u32 flags;
    u32 flags2;
    u8 pad104[8];
    MATRIX mat;
    u8 pad12C[4];
    struct Obj *next;
    u8 pad134[0x10];
    ObjSub *unk144;
    u8 pad148[0x18];
    s16 type;
} Obj;

typedef struct {
    char *name;
    s32 pad4;
    s16 level;
    u8 padA[0x3A];
} ShipType;

typedef struct {
    u8 pad0[0x1A];
    u8 type;
    u8 pad1B[9];
} MissionEntry;

typedef struct {
    s32 flags;
    u8 pad4[0x26];
    s16 unk2A;
    u8 pad2C[0x38];
} ShipClass;

typedef struct {
    s32 model;
    s32 value;
    MissionEntry *entry;
} BorgSlot;

typedef struct {
    u8 pad0[0xA4];
    s32 unkA4;
    u8 padA8[0x32C];
    VECTOR dirs[14];
    u8 pad4B4[0xE0];
    s32 unk594;
    s32 unk598;
    u8 pad59C[0x20];
    Obj *tubeA;
    Obj *tubeB;
    Obj *core;
    Obj *ship0;
    Obj *ship1;
    u8 pad5D0[4];
    s32 unk5D4;
    s32 unk5D8;
    BorgSlot slots[6];
    VECTOR points[3];
    u8 pad654[0x20];
    s32 unk674;
    s32 unk678;
    s32 unk67C;
    s32 unk680;
    s32 unk684;
} BorgState;

typedef struct {
    Obj *obj;
    void *unk4;
    void *unk8;
    void *unkC;
    u8 pad10[0x40];
    s32 unk50;
    s16 unk54;
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    u8 pad5C[0x54];
} BorgTube;

typedef struct { s32 w[42]; } Blob168;
typedef struct { s32 w[28]; } Blob112;

void *Mem_Alloc(s32 size);
Obj *Obj_GetListHead(s32 list);
s32 strcmp(const char *a, const char *b);
s32 Mission_FindModel(char *name);
Obj *Obj_Create(s32 model, s32 a, s32 b, s32 c, s32 d);
Obj *Ship_Create(s32 model, s32 a, s32 b, s32 c, s32 d);
void Math_CopyVec3(void *a, void *b);
void Math_SubVec3(void *a, void *b);
void Math_AddVec3(void *a, void *b);
void ApplyMatrixLV(MATRIX *m, VECTOR *a, VECTOR *b);
void Math_CopyMatrixRot(MATRIX *a, MATRIX *b);
void Math_RotateMatrixY(MATRIX *a, MATRIX *b, s32 angle);
void Math_NormalizeVector(VECTOR *a, VECTOR *b);
void BorgTube_Init(BorgTube *t);
void BorgTube_ResetPickup(void);
void BorgTube_OpenDoor(void *p);
void Callback_Nop(void);
void func_800D3638(void);
void Borg_DestroyObject(void);

extern BorgState *D_80117144;
extern ShipClass D_8005C9B0[];
extern ShipType *g_ShipTypes;
extern u16 D_8011C30C;
extern MissionEntry *D_8011C310;
extern char D_8006CCBC[];
extern char D_8006CCC4[];
extern char D_8006CCCC[];
extern char D_8006CCD4[];
extern char D_8006CCDC[];
extern char D_8006CCE4[];
extern char D_8006CCEC[];
extern char D_8006CCF4[];
extern char D_8006CCFC[];
extern VECTOR D_8011872C;
extern VECTOR D_8011873C;
extern VECTOR D_8011874C;
extern VECTOR D_8011875C;
extern VECTOR D_8011876C;
extern BorgTube D_8011DE08;
extern BorgTube D_8011DD58;
extern Blob168 D_80117EE8;
extern Blob168 D_80117F90;
extern u8 D_8011719C[];
extern u8 D_801171AC[];
extern Blob112 D_8011864C;
extern Blob112 D_801186BC;
extern u8 D_80118038[];
extern u8 D_80118048[];
extern s32 D_80056A9C;
extern s32 g_FrameCounter;

void Borg_InitLevel(void) {
    Obj *o;
    Obj *it;
    Obj *ob;
    Obj *s0o, *s1o, *sh;
    s32 m;
    MissionEntry *entry;
    ShipType *type;
    s32 i, j, k;
    Obj *a, *b, *c;
    VECTOR *p, *v, *w, *u;

    D_80117144 = Mem_Alloc(0x688);
    D_80117144->tubeA = (Obj *)-1;
    D_80117144->unk674 = 0;

    for (it = Obj_GetListHead(1); it != NULL; it = it->next) {
        if (it->active != 0 && (D_8005C9B0[it->type].flags & 0x10)) {
            D_80117144->core = it;
        }
    }

    for (i = 0; i < D_8011C30C; i++) {
        entry = &D_8011C310[i];
        type = &g_ShipTypes[entry->type];
        if (strcmp(type->name, D_8006CCBC) == 0) {
            D_80117144->tubeA = o = Obj_Create(Mission_FindModel(type->name), 0, 0, 0, 1);
            o->level = type->level;
        } else if (strcmp(type->name, D_8006CCC4) == 0) {
            D_80117144->tubeB = ob = Obj_Create(Mission_FindModel(type->name), 0, 0, 0, 1);
            ob->level = type->level;
        } else if (strcmp(type->name, D_8006CCCC) == 0) {
            D_80117144->ship0 = sh = Ship_Create(Mission_FindModel(type->name), 0, 0, 0, 1);
            sh->level = type->level;
            D_80117144->ship1 = sh = Ship_Create(Mission_FindModel(type->name), 0, 0, 0, 1);
            sh->level = type->level;
            D_80117144->ship0->unkF8 = D_8005C9B0[D_80117144->ship0->type].unk2A;
            D_80117144->ship0->unkF8 = D_80117144->ship0->unkF8 << D_80117144->ship0->level;
            D_80117144->ship1->unkF8 = D_80117144->ship0->unkF8;
        } else if (strcmp(type->name, D_8006CCD4) == 0) {
            D_80117144->slots[5].model = Mission_FindModel(type->name);
            D_80117144->slots[5].value = type->level;
            D_80117144->slots[5].entry = entry;
        } else if (strcmp(type->name, D_8006CCDC) == 0) {
            D_80117144->slots[4].model = Mission_FindModel(type->name);
            D_80117144->slots[4].value = type->level;
            D_80117144->slots[4].entry = entry;
        } else if (strcmp(type->name, D_8006CCE4) == 0) {
        } else if (strcmp(type->name, D_8006CCEC) == 0) {
            D_80117144->slots[0].model = Mission_FindModel(type->name);
            D_80117144->slots[0].value = type->level;
            D_80117144->slots[0].entry = entry;
        } else if (strcmp(type->name, D_8006CCF4) == 0) {
            D_80117144->slots[1].model = Mission_FindModel(type->name);
            D_80117144->slots[1].value = type->level;
            D_80117144->slots[1].entry = entry;
        } else if (strcmp(type->name, D_8006CCFC) == 0) {
            D_80117144->slots[2].model = Mission_FindModel(type->name);
            D_80117144->slots[2].value = type->level;
            D_80117144->slots[2].entry = entry;
        }
    }

    D_80117144->core->flags &= ~0x10000;
    D_80117144->tubeA->flags |= 0x10000;
    D_80117144->tubeB->flags |= 0x10000;
    a = D_80117144->tubeA;
    b = D_80117144->tubeB;
    c = D_80117144->core;
    c->unk38 = 0;
    b->unk38 = 0;
    a->unk38 = 0;

    Math_CopyVec3(&D_8011874C, &D_80117144->points[0]);
    Math_CopyVec3(&D_8011875C, &D_80117144->points[1]);
    Math_CopyVec3(&D_8011876C, &D_80117144->points[2]);
    Math_SubVec3(&D_80117144->points[0], &D_8011873C);
    Math_SubVec3(&D_80117144->points[1], &D_8011873C);
    Math_SubVec3(&D_80117144->points[2], &D_8011873C);
    Math_CopyVec3(&D_80117144->core->pos, &D_80117144->ship0->pos);
    Math_CopyVec3(&D_80117144->core->pos, &D_80117144->tubeA->pos);
    Math_CopyVec3(&D_80117144->core->pos, &D_80117144->tubeB->pos);
    ApplyMatrixLV(&D_80117144->core->mat, &D_80117144->points[0], &D_80117144->points[0]);
    ApplyMatrixLV(&D_80117144->core->mat, &D_80117144->points[1], &D_80117144->points[1]);
    ApplyMatrixLV(&D_80117144->core->mat, &D_80117144->points[2], &D_80117144->points[2]);
    ApplyMatrixLV(&D_80117144->core->mat, &D_8011872C, &D_8011872C);
    Math_CopyMatrixRot(&D_80117144->core->mat, &D_80117144->ship0->mat);
    Math_CopyMatrixRot(&D_80117144->core->mat, &D_80117144->tubeA->mat);
    Math_CopyMatrixRot(&D_80117144->core->mat, &D_80117144->tubeB->mat);
    Math_AddVec3(&D_80117144->ship0->pos, &D_80117144->points[0]);
    Math_AddVec3(&D_80117144->tubeA->pos, &D_80117144->points[1]);
    Math_AddVec3(&D_80117144->tubeB->pos, &D_80117144->points[2]);
    D_80117144->ship1->pos = D_80117144->ship0->pos;
    Math_RotateMatrixY(&D_80117144->ship0->mat, &D_80117144->ship1->mat, 0x800);
    D_80117144->ship1->level = D_80117144->ship0->level;

    D_8011DE08.unk4 = &D_80117F90;
    D_8011DE08.unk8 = D_8011719C;
    D_8011DE08.unkC = D_801171AC;
    D_8011DE08.unk56 = 0x6C;
    D_8011DD58.unk4 = &D_801186BC;
    D_8011DD58.unk8 = D_80118038;
    D_8011DD58.unkC = D_80118048;
    D_8011DD58.unk54 = 1;
    D_8011DE08.unk50 = 0;
    D_8011DE08.unk58 = 0;
    D_8011DE08.unk54 = 0;
    D_8011DD58.unk50 = 0;
    D_8011DD58.unk58 = 0;
    D_8011DD58.unk56 = 0x30;

    for (i = 0, p = D_80117144->dirs; i < 14; p++, i++) {
        p->x = 0;
        p->y = 0;
        p->z = 0;
    }
    p = &D_80117144->dirs[6];
    v = D_80117144->dirs;
    D_80117144->dirs[0].x = 0x1000;
    D_80117144->dirs[1].x = -0x1000;
    D_80117144->dirs[2].y = 0x1000;
    D_80117144->dirs[3].y = -0x1000;
    D_80117144->dirs[4].z = 0x1000;
    D_80117144->dirs[5].z = -0x1000;

    for (m = 0; m < 2; v++, m++) {
        for (j = 0, w = &D_80117144->dirs[2]; j < 2; w++, j++) {
            for (k = 0, u = &D_80117144->dirs[4]; k < 2; u++, k++) {
                p->x = (v->x + w->x + u->x) / 3;
                p->y = (v->y + w->y + u->y) / 3;
                p->z = (v->z + w->z + u->z) / 3;
                Math_NormalizeVector(p, p);
                p++;
            }
        }
    }

    D_8011DE08.obj = D_80117144->tubeA;
    D_8011DD58.obj = D_80117144->tubeB;
    BorgTube_Init(&D_8011DE08);
    BorgTube_Init(&D_8011DD58);

    D_80117144->tubeA->onUpdate = Callback_Nop;
    D_80117144->tubeB->onUpdate = Callback_Nop;
    D_80117144->ship0->onUpdate = Callback_Nop;
    D_80117144->ship0->flags &= ~0x10000;
    D_80117144->ship1->onUpdate = Callback_Nop;
    D_80117144->ship1->flags &= ~0x10000;
    D_80117144->tubeB->flags &= ~0x10000;
    D_80117144->tubeA->flags &= ~0x10000;
    s0o = D_80117144->ship0;
    s1o = D_80117144->ship1;
    s0o->unk38 = 0;
    s1o->unk38 = 0;
    D_8011DE08.unk5A = -1;
    D_8011DD58.unk5A = -1;
    D_80117144->unkA4 = 0;
    D_80117144->unk678 = 1;
    D_80117144->unk67C = 1;
    D_80117144->unk5D4 = 1;
    D_80056A9C = 1;
    D_80117144->core->flags |= 0x800000;
    D_80117144->core->flags &= ~0x8000;
    D_80117144->core->flags2 |= 0x20;
    D_80117144->core->unk144->flags &= ~1;
    D_80117144->tubeB->flags |= 0x800000;
    D_80117144->tubeB->flags &= ~0x8000;
    D_80117144->tubeB->flags2 |= 0x20;
    D_80117144->tubeB->unk50 = func_800D3638;
    D_80117144->tubeA->flags |= 0x800000;
    D_80117144->tubeA->flags &= ~0x8000;
    D_80117144->tubeA->flags2 |= 0x20;
    D_80117144->ship0->flags |= 0x800000;
    D_80117144->ship0->flags &= ~0x8000;
    D_80117144->ship1->flags |= 0x800000;
    D_80117144->ship1->flags &= ~0x8000;
    D_80117144->core->onDestroy = Borg_DestroyObject;
    BorgTube_ResetPickup();

    D_80117F90 = D_80117EE8;
    D_801186BC = D_8011864C;
    BorgTube_OpenDoor((u8 *)D_8011DE08.unk4 + 0x38);

    D_80117144->unk5D8 = 0;
    D_80117144->unk594 = 0;
    D_80117144->unk680 = 0;
    D_80117144->unk684 = g_FrameCounter;
    D_80117144->unk598 = 0;
}
