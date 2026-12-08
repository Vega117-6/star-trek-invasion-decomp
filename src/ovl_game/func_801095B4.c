#include "common.h"
/** Borg_StartCoreBattle @ 0x801095B4 (GAME.OVL) [confirmed]
 * Called by Borg_UpdateState4 when player node 8011DE62==0x67: configures 5CC/5C8 (draw, update 80107BBC,
 * 0x10000), creates core BGTUCC (hull 300, +0xFC|=0x20, update 80105334, +0x50=OnCoreDestroyed), SpawnRingPods,
 * sets pod flags of +0x5C4, Snd_StartWarbleLoop.
 */

typedef struct Ship Ship;
typedef struct Owner { u8 pad[0x50]; s32 f50; } Owner;
typedef struct Slot { u32 flags; u32 pad[3]; } Slot;
typedef struct Cfg { u8 pad[0x144]; u32 *slots; } Cfg;

struct Ship {
    Owner *owner;
    u8 pad04[9];
    s8 level;
    u8 pad0e[6];
    s32 x, y, z;
    u8 pad20[0x18];
    s32 field38;
    s32 field3C;
    void (*onUpdate)(void);
    u8 pad44[4];
    void (*onDraw)(void);
    u8 pad4C[4];
    void (*onDestroy)(void);
    void *link;
    u8 pad58[4];
    s32 field5C;
    u8 pad60[0x98];
    s32 shift;
    u32 flags;
    u32 flags2;
};

typedef struct Game {
    u8 pad[0x5C4];
    u8 *p5C4;
    Ship *coreA;
    Ship *coreB;
    Ship *core;
    u8 pad5D4[0x38];
    s32 shipType;
    s32 levelArg;
    s32 destroyArg;
} Game;

extern Game *D_80117144;
extern s32 D_801206CC;
extern s16 D_801206D0;
extern s16 D_801206D2;
extern s16 D_801206D4;
extern s32 D_801206E0;
extern s32 D_801206E4;
extern u8 D_8005C9DA[];
void Callback_Nop(void);
void Borg_DrawCoreAssembly(void);
void Borg_OnCoreDestroyed(void);
void func_80105334(void);
void func_80107BBC(void);
void Borg_SpawnRingPods(void);
void Snd_StartWarbleLoop(void *);
void Ship_SetColorLevelsAndDepthBias(Ship *, s32);
Ship *Ship_Create(s32, s32, s32, s32, s32);

void Borg_StartCoreBattle(void) {
    Ship *ship;
    s32 lvl;
    u32 *last;

    D_80117144->coreB->onUpdate = Callback_Nop;
    D_80117144->coreB->flags |= 0x10000;
    Ship_SetColorLevelsAndDepthBias(D_80117144->coreB, -10000);
    D_80117144->coreA->onUpdate = Borg_DrawCoreAssembly;
    D_80117144->coreA->flags |= 0x10000;
    D_80117144->coreA->onDraw = func_80107BBC;
    D_80117144->coreA->link = D_80117144->coreB;
    D_80117144->coreA->flags2 |= 0x4000000;
    D_801206CC = 0;
    D_801206E4 = 0;
    D_801206D0 = 0;
    D_801206D2 = 0;
    D_801206D4 = 0;
    D_801206E0 = 0;
    Ship_SetColorLevelsAndDepthBias(D_80117144->coreA, -10000);
    ship = Ship_Create(D_80117144->shipType, 0, 0, 0, 1);
    D_80117144->core = ship;
    ship->flags |= 0x10000;
    D_80117144->core->flags2 |= 0x2000;
    D_80117144->core->x = D_80117144->coreA->x;
    D_80117144->core->y = D_80117144->coreA->y;
    D_80117144->core->z = D_80117144->coreA->z;
    D_80117144->core->level = D_80117144->levelArg;
    D_80117144->core->shift = *(s16 *)(D_8005C9DA + D_80117144->shipType * 100);
    lvl = D_80117144->core->level;
    if (lvl > 0) {
        D_80117144->core->shift = D_80117144->core->shift << lvl;
    } else {
        D_80117144->core->shift = D_80117144->core->shift >> -lvl;
    }
    D_80117144->core->field38 = 0;
    D_80117144->core->field3C = 300;
    D_80117144->core->owner->f50 = D_80117144->destroyArg;
    D_80117144->core->onDestroy = Borg_OnCoreDestroyed;
    D_80117144->core->onDraw = func_80105334;
    D_80117144->core->onUpdate = Callback_Nop;
    *(s32 *)((u8 *)D_80117144->core + 0x54) = 10;
    D_80117144->core->field5C = 300;
    D_80117144->core->flags |= 0x20;
    D_80117144->core->flags2 |= 0x4000000;
    Ship_SetColorLevelsAndDepthBias(D_80117144->core, 5000);
    Borg_SpawnRingPods();
    (*(u32 **)(D_80117144->p5C4 + 0x144))[4] |= 1;
    (*(u32 **)(D_80117144->p5C4 + 0x144))[8] |= 1;
    (*(u32 **)(D_80117144->p5C4 + 0x144))[12] |= 1;
    (*(u32 **)(D_80117144->p5C4 + 0x144))[16] |= 1;
    last = *(u32 **)(D_80117144->p5C4 + 0x144);
    last[20] &= ~1;
    Snd_StartWarbleLoop(last);
}
