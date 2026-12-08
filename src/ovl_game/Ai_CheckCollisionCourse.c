#include "common.h"
/** Ai_CheckCollisionCourse @ 0x80084EB0 (GAME.OVL) [confirmed]
 * True if the Z axes of the two ships have dot <= 0 (opposite courses) and distance < 1.5*(radius A + radius B);
 * writes the avoidance point (the other's radius in the direction of the ship). Sole caller Ai_FindObstacle (for
 * capitals).
 */

extern s32 Math_DotProduct(s32 *, s32 *);
extern void Math_NormalizeVector(void *, void *);
extern void Vec3_AddInPlace(void *, void *);
extern void Vec3_Sub(void *, void *, void *);

s32 Ai_CheckCollisionCourse(void *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 sp10[3];
    s32 sp20[3];
    s32 pad;

    sp10[0] = *(s16 *)((u8 *)arg0 + 0x110);
    sp10[1] = *(s16 *)((u8 *)arg0 + 0x116);
    sp10[2] = *(s16 *)((u8 *)arg0 + 0x11C);
    sp20[0] = *(s16 *)((u8 *)arg1 + 0x110);
    sp20[1] = *(s16 *)((u8 *)arg1 + 0x116);
    sp20[2] = *(s16 *)((u8 *)arg1 + 0x11C);
    if (Math_DotProduct(sp10, sp20) > 0) {
        return 0;
    }
    if ((((*(s32 *)((u8 *)arg0 + 0xF8) + *(s32 *)((u8 *)arg1 + 0xF8)) * 3) >> 1) < arg2) {
        return 0;
    }
    Vec3_Sub(arg3, (u8 *)arg0 + 0x14, (u8 *)arg1 + 0x14);
    Math_NormalizeVector(arg3, arg3);
    ((s32 *)arg3)[0] = (((s32 *)arg3)[0] * *(s32 *)((u8 *)arg1 + 0xF8)) >> 12;
    ((s32 *)arg3)[1] = (((s32 *)arg3)[1] * *(s32 *)((u8 *)arg1 + 0xF8)) >> 12;
    ((s32 *)arg3)[2] = (((s32 *)arg3)[2] * *(s32 *)((u8 *)arg1 + 0xF8)) >> 12;
    Vec3_AddInPlace(arg3, (u8 *)arg1 + 0x14);
    return 1;
}
