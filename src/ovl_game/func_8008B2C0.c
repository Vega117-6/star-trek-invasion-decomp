#include "common.h"
/** Ship_StartWarpJump @ 0x8008B2C0 (GAME.OVL) [confirmed]
 * Read: speed from Obj_GetSpeed (min 0x32)<<8, +0x48=Ship_UpdateWarpJump, timer +0x58=param_3*30, +0x5c=param_4,
 * Snd_Play 0x72, draw Ship_DrawWarpStretch or ...Model if flag +0xfc&0x60000; caller Script_Cmd_WarpJump.
 */

typedef struct Link { u8 pad[0x12]; s16 flag; } Link;
typedef struct Body {
    u8 pad0[0x28]; s32 speedA; s32 speedB;
    u8 pad1[0x1C]; Link *link; s32 pad4; s32 target;
    u8 pad2[0x110]; s32 noWarp;
} Body;
typedef struct Ship {
    Body *body;
    u8 pad0[0x3C]; void *draw; void *drawSave; void *update;
    u8 pad1[8]; s32 time; s32 limit; s32 arg;
    u8 pad2[0x9C]; u32 flagsA; u32 flagsB; u32 flagsC;
    u8 pad3[0x5E]; u8 phase;
} Ship;
extern s32 Obj_GetSpeed(void *obj);
extern void Snd_Play(s32 id, s32 volume);
extern void Ship_UpdateWarpJump(void);
extern void Ship_DrawWarpStretch(void);
extern void Ship_DrawWarpStretchModel(void);

void Ship_StartWarpJump(Ship *ship, s32 target, s32 dist, s32 arg) {
    Body *body;
    s32 speed = Obj_GetSpeed(ship);
    if (speed < 0x32) {
        speed = 0x32;
    }
    ship->body->speedB = speed << 8;
    ship->body->speedA = ship->body->speedB;
    body = ship->body;
    ship->update = Ship_UpdateWarpJump;
    ship->phase = 0;
    ship->time = 0;
    ship->limit = dist * 30;
    ship->arg = arg;
    body->target = target;
    ship->flagsB |= 0x400000;
    ship->flagsC |= 0x40000;
    Snd_Play(0x72, 0xF);
    if (ship->body->link != 0) {
        ship->body->link->flag = 1;
    }
    if (ship->body->noWarp == 0) {
        ship->drawSave = ship->draw;
    }
    if (ship->flagsA & 0x60000) {
        ship->draw = Ship_DrawWarpStretchModel;
    } else {
        ship->draw = Ship_DrawWarpStretch;
    }
}
