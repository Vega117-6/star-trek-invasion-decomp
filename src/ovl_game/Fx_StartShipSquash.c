#include "common.h"
/** Fx_StartShipSquash @ 0x800913EC (GAME.OVL) [confirmed]
 * Verified: if the ship has a buffer at *(ship)+0x168 calls Ship_ApplySpawnFlags and frees it; disables ship
 * drawing (+0x40 = LAB_80030514); Obj_Create with the same model (ship+0x160), +0xD0=ship,
 * +0x40=Fx_DrawShipSquash, +0x58=mode (param_2), +0x70=15; mode 1 starts at state 0 with X scale +0x64=0 and Y
 * +0x68=5, target 0x10000 step 6000; otherwise state 2 (tint in, +0x74=0); Color_InitFade(+0x78, 0x90FF90 ->
 * 0xFF00, 15 frames); ship flag +0xFC|=0x10. The only caller in the decompilation is
 * Script_Cmd_ShipOverlayEffect (800A39B4); Obj_CloneShip does not appear among the callers.
 */

typedef struct ShipData {
    u8 pad000[0x168];
    void *savedFlags;
} ShipData;

typedef struct SquashSource {
    ShipData *ship;
    u8 pad04[0x0D - 4];
    u8 kind;
    u8 pad0E[0x40 - 0x0E];
    void *callback;
    u8 pad44[0xFC - 0x44];
    s32 flags;
    u8 pad100[0x160 - 0x100];
    s16 shipId;
} SquashSource;

typedef struct SquashFx {
    u8 pad00[0x0D];
    u8 kind;
    u8 pad0E[0x40 - 0x0E];
    void *update;
    u8 pad44[0x54 - 0x44];
    s32 phase;
    s32 variant;
    s32 scale;
    s32 timerA;
    s32 timerB;
    s32 timerC;
    s32 unk6C;
    s32 priority;
    s32 unk74;
    u8 pad78[0xD0 - 0x78];
    SquashSource *owner;
} SquashFx;

s32 Ship_RestoreSuspendedFlags(void *, s32);
void Mem_Free(s32);
void *Obj_Create(s16, s32, s32, s32, s32);
void Color_InitFade(void *, s32, s32, s32, s32);
extern s32 Callback_Nop;
void Fx_DrawShipSquash(void);

void Fx_StartShipSquash(SquashSource *src, s32 arg1) {
    SquashFx *fx;
    s32 savedFlags;
    s32 variant;
    u8 kind;
    u8 *fade;
    ShipData *ship;

    
    ship = src->ship;
    savedFlags = ship->savedFlags;
    if (savedFlags != 0) {
        Ship_RestoreSuspendedFlags(src, savedFlags);
        Mem_Free(src->ship->savedFlags);
        src->ship->savedFlags = 0;
    }
    src->callback = &Callback_Nop;
    fx = Obj_Create(src->shipId, 0, 0, 0, 1);
    fx->owner = src;
    fx->update = Fx_DrawShipSquash;
    kind = src->kind;
    fx->variant = arg1;
    fx->priority = 0xF;
    fx->kind = kind;
    fade = (u8 *) fx + 0x54;
    if (fx->variant == 1) {
        fx->scale = 0x10000;
        fx->timerA = 0x1770;
        fx->phase = 0;
        fx->timerB = 0;
        fx->timerC = 5;
    } else {
        fx->phase = 2;
        fx->scale = 0x10000;
        fx->unk74 = 0;
    }
    Color_InitFade(fade + 0x24, 0x90FF90, 0xFF00, 0xF, 0);
    src->flags = src->flags | 0x10;
}
