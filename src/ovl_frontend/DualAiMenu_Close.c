#include "common.h"
/** DualAiMenu_Close @ 0x80080E44 (FRONTEND.OVL) [confirmed]
 * Read: exit animation of widgets 0x105-0x107 of screen 20.
 */

void DualAiMenu_Close(void *arg0, void *arg1) {
    void *temp_a2;
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + 0x107C);
    temp_a2 = *(void **)((u8 *)temp_v1 + 0x10);
    *(u16 *)((u8 *)temp_v1 + 4) = (u16)(*(u16 *)((u8 *)temp_v1 + 4) | 1);
    *(s32 *)((u8 *)temp_a2 + 0x18) = 0;
    *(s32 *)((u8 *)temp_a2 + 0x10) = (-*(s16 *)((u8 *)temp_v1 + 0x1E)) << 16;
    temp_v1 = *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + 0x106C);
    temp_a2 = *(void **)((u8 *)temp_v1 + 0x10);
    *(u16 *)((u8 *)temp_v1 + 4) = (u16)(*(u16 *)((u8 *)temp_v1 + 4) | 1);
    *(s32 *)((u8 *)temp_a2 + 0x18) = 8;
    *(s32 *)((u8 *)temp_a2 + 0x10) = (-*(s16 *)((u8 *)temp_v1 + 0x1E)) << 16;
    temp_v1 = *(void **)((u8 *)*(void **)((u8 *)arg0 + 4) + 0x105C);
    temp_a2 = *(void **)((u8 *)temp_v1 + 0x10);
    *(u16 *)((u8 *)temp_v1 + 4) = (u16)(*(u16 *)((u8 *)temp_v1 + 4) | 1);
    *(s32 *)((u8 *)temp_a2 + 0x18) = 0x10;
    *(s32 *)((u8 *)temp_a2 + 0x10) = 0;
    *(s32 *)((u8 *)temp_a2 + 4) = 0;
    *(s8 *)((u8 *)arg1 + 0x12) = 3;
}
