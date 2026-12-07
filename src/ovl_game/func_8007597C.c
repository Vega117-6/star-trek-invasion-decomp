/** Proj_CreateTargetProxy @ 0x8007597C (GAME.OVL) [confirmed]
 * Read: Obj_Create(0,projectile pos +0x2C..34,4), +0x48=Proj_UpdateTargetProxy, +0x54=projectile, radius
 * +0xf8=500, flag +0xfc|=0x8000, color +0x140=0x10101, identity matrix; callers Proj_FireClass11 and
 * Projectile_Spawn*.
 */
#include "common.h"

void *Obj_Create(s32, s32, s32, s32, s32);
s32 Math_SetIdentityMatrix(void *, void *);
void Proj_UpdateTargetProxy(void);

void Proj_CreateTargetProxy(void *arg0, s32 arg1) {
    u8 *obj;
    s32 flags;
    s32 field14;

    obj = Obj_Create(0, *(s32 *)((u8 *)arg0 + 0x2C), *(s32 *)((u8 *)arg0 + 0x30), *(s32 *)((u8 *)arg0 + 0x34), 4);
    if (obj != NULL) {
        flags = *(s32 *)(obj + 0xFC);
        *(s8 *)(obj + 0x167) = 1;
        *(void **)(obj + 0x48) = Proj_UpdateTargetProxy;
        *(s32 *)(obj + 0x140) = 0x10101;
        *(void **)(obj + 0x54) = arg0;
        *(s32 *)(obj + 0xF8) = 0x1F4;
        *(s32 *)(obj + 0xFC) = flags | 0x8000;
        *(s32 *)(obj + 0xD0) = *(s32 *)((u8 *)arg0 + 0x10);
        field14 = *(s32 *)((u8 *)arg0 + 0x14);
        *(s32 *)(obj + 0xD8) = arg1;
        *(s32 *)(obj + 0xD4) = field14;
        Math_SetIdentityMatrix(obj + 0x10C, obj);
    }
}
