#include "common.h"

extern u8 *g_ShipTypes;

void func_800C87B4(u8 *arg0) {
    u8 *temp_a1;
    u8 *table;
    u8 idx;

    temp_a1 = *(u8 **)(arg0 + 0x1C);
    *(u32 *)(*(u8 **)(temp_a1 + 0x144) + 0) |= 8;
    table = g_ShipTypes;
    idx = arg0[0x1A];
    *(u16 *)(*(u8 **)(temp_a1 + 0x144) + 0x8) = *(u16 *)(table + idx * 0x44 + 0x3C);
    *(u32 *)(*(u8 **)(temp_a1 + 0x144) + 0x10) |= 8;
    table = g_ShipTypes;
    idx = arg0[0x1A];
    *(u16 *)(*(u8 **)(temp_a1 + 0x144) + 0x18) = *(u16 *)(table + idx * 0x44 + 0x3C);
    *(u32 *)(*(u8 **)(temp_a1 + 0x144) + 0x20) |= 8;
    table = g_ShipTypes;
    idx = arg0[0x1A];
    *(u16 *)(*(u8 **)(temp_a1 + 0x144) + 0x28) = *(u16 *)(table + idx * 0x44 + 0x3C);
}
