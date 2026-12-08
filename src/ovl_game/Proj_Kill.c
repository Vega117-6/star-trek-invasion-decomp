#include "common.h"
/** Proj_Kill @ 0x80072328 (GAME.OVL) [confirmed]
 * Calls WeaponType_OnProjectileFree(+1) and Proj_UnregisterIncoming; if active clears byte +0, queues it in
 * g8011a1f0[g8011a498++], with flag +8&0x1000 Mem_Free(+0x58) and with 0x2000 Trail_Release(+0x58); actual
 * recovery is deferred to Proj_FlushDeleted; 23 callers.
 */

typedef struct Proj {
    u8 active;
    u8 type;
    u8 pad2[6];
    u16 flags;
    u8 padA[0x4E];
    void *buf;
} Proj;

extern void WeaponType_OnProjectileFree(u8 t);
extern void Proj_UnregisterIncoming(Proj *p);
extern void Mem_Free(void *p);
extern void Trail_Release(void *p);
extern Proj *D_8011A1F0[];
typedef struct { s32 count; } FreeCount;
extern FreeCount D_8011A498;

void Proj_Kill(Proj *p) {
    WeaponType_OnProjectileFree(p->type);
    Proj_UnregisterIncoming(p);
    if (p->active != 0) {
        p->active = 0;
        D_8011A1F0[D_8011A498.count] = p;
        D_8011A498.count = D_8011A498.count + 1;
        if (p->flags & 0x1000) {
            Mem_Free(p->buf);
            p->buf = 0;
        }
        if (p->flags & 0x2000) {
            Trail_Release(p->buf);
        }
    }
}
