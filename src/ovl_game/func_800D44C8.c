#include "common.h"

extern void Callback_Nop(void);
typedef struct {
    s32 flags;
    s32 x, y, z;
    s32 pad10;
    s32 tx, ty, tz;
    s32 pad20;
    s32 vx, vy, vz;
    s32 pad30;
    void (*fn)(void);
} Mover;

void func_800D44C8(Mover *m) {
    s32 vx, tx;
    m->x += (m->vx * 500) >> 12;
    vx = m->vx;
    m->y += (m->vy * 500) >> 12;
    m->z += (m->vz * 500) >> 12;
    tx = m->tx;
    if ((m->x * vx) >> 12 < tx) return;
    if ((m->y * m->vy) >> 12 < m->ty) return;
    if ((m->z * m->vz) >> 12 < m->tz) return;
    m->fn = Callback_Nop;
    m->x = (tx * vx) >> 12;
    m->flags = (m->flags & ~4) | 2;
    m->y = (m->ty * m->vy) >> 12;
    m->z = (m->tz * m->vz) >> 12;
}
