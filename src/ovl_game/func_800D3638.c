#include "common.h"

typedef struct { u8 pad[0x678]; s32 state; } Unk117144;
extern Unk117144 *D_80117144;
typedef struct Handler { u8 pad[0x4C]; void (*fn)(struct Handler *); } Handler;
void func_800D3638(Handler *h) {
    D_80117144->state = 9;
    h->fn(h);
}
