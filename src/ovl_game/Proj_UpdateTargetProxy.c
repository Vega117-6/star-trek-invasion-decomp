#include "common.h"
/** Proj_UpdateTargetProxy @ 0x80075A28 (GAME.OVL) [confirmed]
 * Read: the proxy's +0x48; if projectile +0x74==0 clears 0x8000 of +0xfc; if projectile dead Obj_Destroy,
 * otherwise saves previous pos in +0x20..28, copies +0x2C..34 to +0x14..1C and alternates color +0x140
 * 0xff8080/0x101010 with DAT_800569bc&1.
 */

extern void Obj_Destroy(void *, void *, void *);
extern s32 g_FrameCounter;

void Proj_UpdateTargetProxy(u8 *arg0) {
    u8 *temp_a2;
    s32 frame;

    temp_a2 = *(u8 **)(arg0 + 0x54);
    if (*(s32 *)(temp_a2 + 0x74) == 0) {
        *(u32 *)(arg0 + 0xFC) &= 0xFFFF7FFF;
    }
    if (*temp_a2 != 0) {
        *(s32 *)(arg0 + 0x20) = *(s32 *)(arg0 + 0x14);
        *(s32 *)(arg0 + 0x24) = *(s32 *)(arg0 + 0x18);
        *(s32 *)(arg0 + 0x28) = *(s32 *)(arg0 + 0x1C);
        *(s32 *)(arg0 + 0x14) = *(s32 *)(temp_a2 + 0x2C);
        *(s32 *)(arg0 + 0x18) = *(s32 *)(temp_a2 + 0x30);
        frame = g_FrameCounter;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(temp_a2 + 0x34);
        if (frame & 1) {
            *(s32 *)(arg0 + 0x140) = 0x101010;
            return;
        }
        *(s32 *)(arg0 + 0x140) = 0xFF8080;
        return;
    }
    Obj_Destroy(arg0, arg0, temp_a2);
}
