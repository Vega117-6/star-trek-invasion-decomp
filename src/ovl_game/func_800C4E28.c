/** Asteroid_AllocNode @ 0x800C4E28 (GAME.OVL) [confirmed]
 * Takes the head of free list da38, inserts it at the head of active list da34, assigns random +0x50/+0x52 0..15
 * (LOD timer) with xorshift 8005695C and increments da84; returns 0 if empty.
 */
#include "common.h"

extern s32 g_RandomSeed;
extern u8 *D_8011DA34;
extern u8 *D_8011DA38[];
extern u16 D_8011DA84;

u8 *Asteroid_AllocNode(void) {
    u8 *node;
    s32 a;
    s32 b;
    u8 *head;
    u8 *p;

    p = D_8011DA38[0];
    if (p != NULL) {
        node = p;
        D_8011DA38[0] = *(u8 **)(D_8011DA38[0] + 0x60);
        *(s32 *)(D_8011DA38[0] + 0x64) = 0;
        *(s32 *)(node + 0x64) = 0;
        *(u8 **)(node + 0x60) = D_8011DA34;
        if ((head = *(u8 *volatile *)&D_8011DA34) != NULL) {
            *(u8 **)(head + 0x64) = node;
        }
        D_8011DA34 = node;
        a = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        *(s16 *)(node + 0x50) = a & 0xF;
        b = (-a >> 3) ^ (a << 5);
        *(s16 *)(node + 0x52) = b & 0xF;
        *(volatile s32 *)&g_RandomSeed = a;
        *(volatile s32 *)&g_RandomSeed = b;
        D_8011DA84++;
    } else {
        return NULL;
    }
    return node;
}
