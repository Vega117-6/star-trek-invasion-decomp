#include "common.h"
/** Mission_SpawnPlayerTurret @ 0x800DE4A8 (GAME.OVL) [confirmed]
 * Called from Mission_ActivateObject when the ship category (+10) is 0xD = turret of the Typhon TYCOCK
 * (docs/ships.md; missions 10A,13A,13C,14A): creates ship+cabins (TRK 0x2a-0x30), player mode 2, callback
 * Player_OnSpecialShipDestroyed/DestroySpecialShip, 0x80058dca++.
 */

#define F32(p, off) (*(u32 *)((u8 *)(p) + (off)))

typedef struct Body {
    s32 hp;
    u8 pad4[4];
    s16 f8;
    s16 fA;
    u8 padC[0x18 - 0xC];
    s16 f18;
    s16 f1A;
} Body;

typedef struct Ship {
    Body *body;
    u8 pad4[0xD - 4];
    s8 state;
    u8 padE[0x40 - 0xE];
    void (*onUpdate)(void);
    u8 pad44[4];
    void (*onTick)(void);
    void (*onKill)(void);
    void (*onDestroyed)(void);
    u8 pad54[0xF8 - 0x54];
    s32 health;
    u32 flags;
    u32 flags2;
    u32 flags3;
    u8 pad108[0x160 - 0x108];
    s16 trackId;
} Ship;

typedef struct SpawnPoint {
    u8 pad0[0x10];
    s32 posX;
    s32 posY;
    u16 rotX;
    u16 rotY;
    s32 rotZ;
    u8 pad20[0x44 - 0x20];
} SpawnPoint;

typedef struct Slot {
    s32 x;
    u8 pad4[4];
    s32 y;
    s16 mode;
    s16 pad;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 rest[0x1C0 - 0x16];
} Slot;

typedef struct Spawn {
    u8 pad0[0x1A];
    u8 index;
} Spawn;

typedef struct TexInfo {
    u8 pad0[6];
    u16 clut;
    s16 x;
    u8 y;
    u8 padB;
    s16 w;
    s16 h;
} TexInfo;

extern u8 *D_8011C308;
extern SpawnPoint *D_8011C2FC;
extern Ship *D_80115ED4;
extern u8 D_8005B538[];
extern u8 *D_80058C98;
extern u16 D_8005C368;
extern u16 D_8005C36C;
extern s16 D_8005C36A;
extern s16 D_8011E10C;
extern s16 D_8011E10E;
extern s32 D_8011E180;
extern s16 D_8011E184;
extern s16 D_8011E18C;
extern s16 D_80059046;
extern s16 D_8011E164;
extern s32 D_8011E110;
extern s16 D_8011E186;
extern s32 D_8011E188;
extern s16 D_8011E18E;
extern s16 D_8011E166;
extern s16 D_8011E108;
extern s16 D_8011E10A;
extern s16 D_8011E146;
extern volatile s32 D_80056A8C;
extern s16 D_8011E148;
extern struct { Ship *p; } D_8011E168;
#define GD_8011E168 (D_8011E168.p)
extern s16 D_8011E14A;
extern struct { Ship *p; } D_8011E16C;
#define GD_8011E16C (D_8011E16C.p)
extern s16 D_8011E14C;
extern s16 D_8011E14E;
extern s16 D_8011E150;
extern s16 D_8011E152;
extern s32 D_8011E11C;
extern s32 D_8011E124;
extern s32 D_8011E120;
extern s32 D_8011E128;
extern s16 D_8011E130;
extern s16 D_8011E12E;
extern s16 D_8011E12C;
extern s16 D_8011E162;
extern s16 D_8011E17C;
extern s16 D_8011E17E;
extern s32 D_8011E178;
extern s32 D_8011E190;
extern s32 D_8011E194;
extern s32 D_8011E198;
extern s32 D_8011E19C;
extern struct {s16 v;} D_80058DCA;
extern u8 D_8005BDA8[];
extern u8 D_8005BDB0[];
extern u8 D_8005BDB4[];
extern u8 D_8005BDB8[];
extern u8 D_8005BDBA[];
extern u8 D_8005BDBC[];
extern SpawnPoint *D_8011C548[];
extern s16 D_8011E144;
extern TexInfo *D_80056B28;
extern u16 D_80056B2C;
extern s16 D_80056B2E;
extern s32 D_8011E118;
extern s32 D_8011E114;
extern s16 D_8011E138;
extern s16 D_8011E13A;
extern s16 D_8011E13C;
extern s16 D_8011E13E;
extern s16 D_8011E140;
extern s16 D_8011E142;
extern s32 D_8011E134;
extern s16 D_8011E158;
extern s16 D_8011E15A;
extern s16 D_8011E15C;
extern s16 D_8011E15E;
extern s32 D_8011E1A8;
extern s16 D_8011E1CC;
extern s16 D_8011E156;
extern s16 D_8011E160;
extern s32 D_8011E170;
extern s32 D_8011E174;
extern s16 D_8011E154;
extern s32 D_8011D5A0;

extern void Callback_Nop(void);
extern void func_800DEC28(void);
extern void func_80039490(void);
extern void Player_OnTurretDestroyed(void);
extern void Player_DestroyTurretShip(void);

extern Ship *Mission_SpawnShip(Spawn *);
extern void Cam_Init(Ship *, void *);
extern s32 Trk_LoadByIndex(s32, s32);
extern Ship *Ship_Create(s32, s32, s32, s32, s32);
extern void Obj_SetEngineMeshTargetMode(Ship *, s32);
extern void *Res_Load(s32, s32, s32);
extern void Tim_Upload(void *, void *, s32, s32, s32, s32);
extern void Mem_Free(void *);

void Mission_SpawnPlayerTurret(Spawn *spawn) {
    u8 *level;
    SpawnPoint *point;
    Ship *ship;
    void *tmp;
    void *res;
    TexInfo *tex;
    s32 x;
    s32 y;
    s32 w;
    s32 tw;
    s32 h;
    s32 right;
    s32 clut;
    s32 texClut;
    void (*cb)(void);
    u32 f1, f2;
    s32 halfX, halfY;
    u16 lastA, lastC;
    s32 lastB;
    s16 one;

    level = D_8011C308 + 0x478;
    point = D_8011C2FC + spawn->index;
    ship = Mission_SpawnShip(spawn);
    f1 = ship->flags;
    f2 = ship->flags2;
    cb = Callback_Nop;
    ship->onTick = cb;
    ship->onUpdate = func_800DEC28;
    ship->onDestroyed = Player_OnTurretDestroyed;
    ship->onKill = Player_DestroyTurretShip;
    ship->health = 1000;
    ship->state = -2;
    D_80115ED4 = ship;
    ship->flags = f1 | 0x20000;
    ship->flags2 = f2 | 0x201020;
    Cam_Init(ship, D_8005B538);
    D_80058C98 = D_8005B538;
    D_80059046 = 1;
    D_8011E164 = 1;
    h = 0x177000;
    y = D_8005C368;
    x = D_8005C36C;
    D_8011E10C = 0x32A;
    D_8011E10E = -0x4B;
    D_8011E180 = 0x2AF8;
    w = 0x4B0;
    D_8011E184 = 0x514;
    D_8011E110 = 0;
    D_8011E186 = w;
    D_8011E18C = 0x384;
    D_8011E188 = h;
    D_8011E18E = w;
    D_8011E166 = 0x200;
    y <<= 16;
    y >>= 17;
    x <<= 16;
    x >>= 17;
    D_8011E108 = y;
    D_8011E10A = x;
    D_8011E146 = Trk_LoadByIndex(0x2C, 1);
    D_80056A8C = 1;
    D_8011E148 = Trk_LoadByIndex(0x2A, 1);
    D_80056A8C;
    GD_8011E168 = Ship_Create(D_8011E148, 0, 0, 0, 1);
    GD_8011E168->flags3 |= 0x100000;
    F32(GD_8011E168, 0x40) = (u32)cb;
    F32(GD_8011E168, 0x48) = (u32)func_80039490;
    **(s32 **)GD_8011E168 = 10000;
    F32(GD_8011E168, 0xFC) &= ~0x40;
    Obj_SetEngineMeshTargetMode(GD_8011E168, 0xD);
    D_80056A8C = 1;
    D_8011E14A = Trk_LoadByIndex(0x2B, 1);
    D_80056A8C;
    GD_8011E16C = Ship_Create(D_8011E14A, 0, 0, 0, 1);
    GD_8011E16C->flags3 |= 0x100000;
    F32(GD_8011E16C, 0x40) = (u32)cb;
    F32(GD_8011E16C, 0x48) = (u32)cb;
    **(s32 **)GD_8011E16C = 10000;
    F32(GD_8011E16C, 0xFC) &= ~0x40;
    Obj_SetEngineMeshTargetMode(GD_8011E16C, 0xE);
    F32(GD_8011E16C, 0x100) |= 0x4000000;
    *(s16 *)(*(u8 **)GD_8011E16C + 8) = 0;
    *(s16 *)(*(u8 **)GD_8011E16C + 0xA) = 0;
    *(s16 *)(*(u8 **)GD_8011E16C + 0x18) = 0;
    *(s16 *)(*(u8 **)GD_8011E16C + 0x1A) = 0;
    D_8011E14C = Trk_LoadByIndex(0x2D, 1);
    D_8011E14E = Trk_LoadByIndex(0x2E, 1);
    D_8011E150 = Trk_LoadByIndex(0x2F, 1);
    D_8011E152 = Trk_LoadByIndex(0x30, 1);
    D_8011E11C = 0;
    D_8011E124 = 0;
    D_8011E120 = 0;
    D_8011E128 = 0;
    D_8011E130 = 0;
    D_8011E12E = 0;
    D_8011E12C = 0;
    D_8011E162 = 0;
    D_8011E17C = 0;
    D_8011E17E = 0;
    D_8011E178 = 0;
    D_8011E190 = 0;
    D_8011E194 = 0;
    D_8011E198 = 0;
    D_8011E19C = 0;
    *(s16 *)((u8 *)D_8005BDB4 + D_80058DCA.v * 448) = 2;
    *(s32 *)((u8 *)D_8005BDA8 + D_80058DCA.v * 448) = point->posX >> 8;
    *(s32 *)((u8 *)D_8005BDB0 + D_80058DCA.v * 448) = point->posY;
    *(s16 *)((u8 *)D_8005BDB8 + D_80058DCA.v * 448) = point->rotX;
    *(s16 *)((u8 *)D_8005BDBA + D_80058DCA.v * 448) = point->rotY;
    *(s16 *)((u8 *)D_8005BDBC + D_80058DCA.v * 448) = point->rotZ;
    D_8011C548[D_80058DCA.v] = point;
    *(s16 *)(D_80058C98 + 0x98) = 4;
    D_80058DCA.v++;
    if (D_8011E144 == 0) {
        res = Res_Load(0x12B, 0, 0);
        Tim_Upload(res, &D_80056B28, 1, 1, 0, 0);
        Mem_Free(res);
        tex = D_80056B28;
        texClut = tex->clut;
        clut = D_80056B2C;
        D_8011E118 = (D_80056B2E << 6) | (((u32)clut >> 4) & 0x3F);
        D_8011E114 = (s16)(texClut | 0x20);
        h = *(s16 *)((u8 *)tex + 0xE);
        y = tex->y;
        x = tex->x;
        tw = tex->w;
        if (y + h >= 0x100) {
            h = 0xFF - y;
        }
        right = x + tw - 1;
        D_8011E138 = x + (y << 8);
        D_8011E13A = right + (y << 8);
        D_8011E13C = x + ((y + h) << 8);
        D_8011E13E = right + ((y + h) << 8);
        D_8011E140 = tw;
        D_8011E142 = h;
        D_8011E144 = 1;
    }
    D_8011E134 = -0x1E;
    lastA = *(u16 *)(level + 6);
    lastB = D_8005C36A;
    lastC = D_8011E146;
    D_8011E158 = 2;
    D_8011E15A = 0xF0;
    D_8011E15C = 3;
    D_8011E15E = 0x2D;
    D_8011E1A8 = -0x3C;
    D_8011E1CC = 0x96;
    D_8011E156 = 0;
    D_8011E160 = 0;
    D_8011E170 = 0;
    D_8011E174 = 0;
    D_8011E154 = lastA;
    D_8011D5A0 = lastB - 0x30;
    ship->trackId = lastC;
    ship->state = 2;
}
