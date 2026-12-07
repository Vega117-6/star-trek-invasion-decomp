/** Path_ResolveRandomNode @ 0x80081AA4 (GAME.OVL) [confirmed]
 * If the pointer falls in the group table 0x8011C25C (stride 0xC, count 0x8011C258) it randomly picks, with seed
 * 0x8005695C, a member from list 0x8011C270 and returns the node in 0x8011C250 or 0x8011C278 (stride 0x44).
 */
#include "common.h"

extern u32 D_8011C25C;
extern u16 D_8011C258;
extern u8 *D_8011C250;
extern u8 *D_8011C270;
extern u8 *D_8011C278;
extern s32 D_8005695C;

u32 Path_ResolveRandomNode(u32 arg0) {
    s32 seed;
    s32 rem;
    s32 index;
    s32 ref;
    u8 *node;
    u8 *base;

    base = (u8 *)D_8011C25C;
    if (arg0 >= (u32)base) {
        if (arg0 < (u32)base + D_8011C258 * 0xC) {
            rem = D_8005695C;
            seed = ((-rem) >> 3) ^ (rem << 5);
            D_8005695C = seed;
            rem = (seed & 0x7FFFFFFF) % *(u8 *)(arg0 + 4);
            index = *(u16 *)(arg0 + 8) + rem;
            base = D_8011C270 + index * 12;
            ref = *(s32 *)(base + 4);
            if (ref != -1) {
                ref &= 0xFFFF;
                base = D_8011C250;
            } else {
                ref = *(u16 *)(base + 8);
                base = D_8011C278;
            }
            return (u32)(base + (ref * 16 + ref) * 4);
        }
    }
    return arg0;
}
