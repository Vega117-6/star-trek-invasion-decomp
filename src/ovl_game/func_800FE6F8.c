#include "common.h"
/** Boss_Attach @ 0x800FE6F8 (GAME.OVL) [confirmed]
 * obj+0x9C=0x8011FCA0, obj+0x48=Boss_Update, obj+0x98=mode (param), data+0x14=1, and if obj+0x100 bit31 is zero
 * it turns it on and calls Boss_InitParts; returns obj+0x54; called from commands 55/56 (800AD8E4/800AD938).
 */

extern s32 Boss_InitParts(void);
extern void Boss_Update(void);
extern s32 D_8011FCA0;void *Boss_Attach(void *arg0, s8 arg1) {
    u8 *result;
    u32 flags;
    *(s32 **)((u8 *)arg0 + 0x9C) = &D_8011FCA0;
    *(void **)((u8 *)arg0 + 0x48) = Boss_Update;
    *(s16 *)((u8 *)arg0 + 0x92) = 0x10;
    *(s16 *)((u8 *)arg0 + 0x94) = 0xA;
    *(s8 *)((u8 *)arg0 + 0x9A) = 0;
    *(s16 *)((u8 *)arg0 + 0x90) = 0;
    *(s8 *)((u8 *)arg0 + 0x98) = arg1;
    *(s8 *)(*(u8 **)((u8 *)arg0 + 0x9C) + 0x14) = 1;    flags = *(u32 *)((u8 *)arg0 + 0x100);
    result = (u8 *)arg0 + 0x54;
    if ((flags & 0x80000000) == 0) {
        *(u32 *)((u8 *)arg0 + 0x100) = flags | 0x80000000;
        Boss_InitParts();
    }
    return result;
}
