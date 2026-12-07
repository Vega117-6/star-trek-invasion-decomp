/** Carrier_InitController @ 0x801111F0 (GAME.OVL) [confirmed]
 * Zeroes +0x70,+0x71 (state),+0x73,+0x76,+0x8E,+0x8F of the controller, saves the ship +0x64, the ship's mission
 * records (+0x68) and player (+0x6C = ext+0x50 of the ship at DAT_80058C98+4) and installs Carrier_Update in
 * +0x48; sole caller Carrier_StartController.
 */
#include "common.h"

extern void Carrier_Update(void);

void Carrier_InitController(void **arg0, u8 *arg1, void **arg2) {
    s32 a;
    s32 b;

    *(s8 *)(arg1 + 0x70) = 0;
    *(s8 *)(arg1 + 0x71) = 0;
    a = *(s32 *)((u8 *)*arg2 + 0x50);
    *(void ***)(arg1 + 0x64) = arg0;
    *(s8 *)(arg1 + 0x73) = 0;
    *(s8 *)(arg1 + 0x76) = 0;
    *(s8 *)(arg1 + 0x8E) = 0;
    *(s8 *)(arg1 + 0x8F) = 0;
    *(s32 *)(arg1 + 0x6C) = a;
    b = *(s32 *)((u8 *)*arg0 + 0x50);
    *(void **)(arg1 + 0x48) = (void *)Carrier_Update;
    *(s32 *)(arg1 + 0x68) = b;
}
