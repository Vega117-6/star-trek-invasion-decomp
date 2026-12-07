#include "common.h"

extern u8 *D_8011C2FC;

void func_800F7158(void *arg0, void *arg1) {
    u8 *desc;
    u8 *entry;

    desc = *(u8 **)(*(u8 **)arg0 + 0x50);
    entry = D_8011C2FC + desc[0x1A] * 0x44;
    *(s32 *)((u8 *)arg0 + 0x38) += (s16)*(u16 *)(entry + 0xC) >> 1;
    desc = *(u8 **)(*(u8 **)arg0 + 0x50);
    entry = D_8011C2FC + desc[0x1A] * 0x44;
    *(s32 *)((u8 *)arg0 + 0x3C) += (s16)*(u16 *)(entry + 0xE) >> 1;
    *(s32 *)((u8 *)arg1 + 0x158) = 0x258;
    *(s32 *)((u8 *)arg1 + 0x154) = 0x2B2;
}
