#include "common.h"

typedef struct { u8 pad[0x50]; void *onDestroy; u8 pad2[0xA8]; s32 flags; } Ship;
typedef struct { u8 pad[0x1C]; Ship *ship; } Obj;
void Paras_OnDestroyed(void);

void func_800C6AF4(Obj *obj) {
    s32 unused[2];
    Ship *s = obj->ship;
    s32 mask = 0x80000000;
    if (s->flags < 0) {
        s->flags ^= mask;
    }
    s->onDestroy = Paras_OnDestroyed;
}
