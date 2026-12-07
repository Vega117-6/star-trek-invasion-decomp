/** Script_SetRadarVisibility @ 0x800A43E4 (GAME.OVL) [confirmed]
 * Callback for live ship: mode 1 sets bit 0x10000000 of +0x104 (hidden from player 0's radar), mode 2 sets bit
 * 0x20000000 (player 1), mode 0 clears both unless flags +0xfc 0x20000/0x40000; Radar_Draw 0x800a5288 lines
 * 47-48 test them with DAT_80058dcc.
 */
#include "common.h"

typedef struct { u8 pad[0xFC]; u32 flagsA; u32 pad2; u32 flagsB; } Obj;
typedef struct { u8 pad[0x1C]; Obj *obj; } Ctx;
extern s32 Ai_IsPlacedObjectAlive();

s32 Script_SetRadarVisibility(Ctx *ctx, s32 *args) {
    s32 mode;
    Obj *o;

    mode = *args;
    if (Ai_IsPlacedObjectAlive() != 0) {
        o = ctx->obj;
        switch (mode) {
        case 0:
            if (!(o->flagsA & 0x20000)) {
                o->flagsB &= 0xEFFFFFFF;
            }
            if (!(o->flagsA & 0x40000)) {
                o->flagsB &= 0xDFFFFFFF;
            }
            break;
        case 1:
            o->flagsB |= 0x10000000;
            break;
        case 2:
            o->flagsB |= 0x20000000;
            break;
        }
    }
    return 1;
}
