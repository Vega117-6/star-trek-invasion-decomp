#include "common.h"

extern void Callback_Nop(void);

typedef struct {
    s32 flags;
    s32 x, y, z;
    s32 pad10[5];
    s32 vx, vy, vz;
    s32 pad30;
    void (*fn)(void);
} Mover;

void func_800D4674(Mover *m) {
    m->x -= (m->vx * 1000) >> 12;
    m->y -= (m->vy * 1000) >> 12;
    m->z -= (m->vz * 1000) >> 12;
    if (m->x * -m->vx < 0) return;
    if (m->y * -m->vy < 0) return;
    if (m->z * -m->vz < 0) return;
    m->fn = Callback_Nop;
    m->x = 0;
    m->y = 0;
    m->z = 0;
    m->flags = (m->flags & ~8) | 1;
}
