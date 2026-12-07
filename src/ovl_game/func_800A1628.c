#include "common.h"

extern void Callback_Nop(void);
typedef struct { u8 pad0[0x14]; s32 x; s32 y; s32 z; s32 tx; s32 ty; s32 tz; u8 pad1[0x1C]; void *cb; } Obj;
void func_800A1628(Obj *o) { s32 y, ty, z, tz;
    if (o->x == o->tx) {
        if (o->y == o->ty && o->z == o->tz) {
            o->cb = Callback_Nop;
            return;
        }
    }    y = o->y; ty = o->ty;
    o->x = o->x + ((o->x - o->tx) >> 4);
    z = o->z; tz = o->tz;
    o->y = y + ((y - ty) >> 4);
    o->z = z + ((z - tz) >> 4);
}
