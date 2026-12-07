#include "common.h"

extern void memcpy(void *, void *, s32);
void func_80096274(u8 *base, s32 index, u16 size, u16 *count) {
    u8 *p;
    u32 i;
    s32 last;
    p = base + size * index;
    last = *count - 1;
    if (size * (last - index) > 0) {
        for (i = index + 1; i < *count; i++) {
            memcpy(p, p + size, size);
            p += size;
        }
    }
    (*count)--;
}
