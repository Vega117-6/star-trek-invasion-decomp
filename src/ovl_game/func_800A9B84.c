/** Obj_SetNodeSpin @ 0x800A9B84 (GAME.OVL) [confirmed]
 * Callers Ai_OrderSetNodeSpin, Borg/Boss/Carrier_Update: for each node of the model (n=8005c9c0[model*100],
 * commands at node+0x144 step 0x10) writes to cmd+0 0x21/0x22/0x24/0x28 for param_3=0..3 with speed in cmd+8, or
 * 0x60 with cmd+4=param_4<<8 for param_3==4; filter param_2.
 */
#include "common.h"

extern u8 D_8005C9B0[];

void Obj_SetNodeSpin(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *entry;
    u8 *anim;
    u8 *node;
    u8 *out;
    s32 i;

    entry = D_8005C9B0 + *(s16 *)(arg0 + 0x160) * 100;
    anim = *(u8 **)(entry + 0x14);
    if (*(void **)(anim + 0x20) != 0) {
        node = *(u8 **)(arg0 + 0x144);
        for (i = 0; i < *(s16 *)(entry + 0x10); i++) {
            if (arg1 < *(s32 *)(*(u8 **)(anim + 0x20) + 0x28)) {
                out = *(u8 **)(node + 4);
                *(s32 *)(out + 0xC) = arg1;
                if (arg2 == 0) {
                    *(s32 *)(out + 0) = 0x21;
                    *(s32 *)(out + 8) = arg3;
                } else if (arg2 == 1) {
                    *(s32 *)(out + 0) = 0x22;
                    *(s32 *)(out + 8) = arg3;
                } else if (arg2 == 2) {
                    *(s32 *)(out + 0) = 0x24;
                    *(s32 *)(out + 8) = arg3;
                } else if (arg2 == 3) {
                    *(s32 *)(out + 0) = 0x28;
                    *(s32 *)(out + 8) = arg3;
                } else if (arg2 == 4) {
                    *(s32 *)(out + 0) = 0x60;
                    *(s32 *)(out + 4) = arg3 << 8;
                }
            }
            anim += 0x3C;
            node += 0x10;
        }
    }
}
