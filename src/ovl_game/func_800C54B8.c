#include "common.h"
/** Asteroid_FreeNode @ 0x800C54B8 (GAME.OVL) [confirmed]
 * Decrements da84 and the counter of the type (+0x54 = 0 -> da88, 1 -> da8a), detaches the node from the active
 * list (next +0x60 prev +0x64) and puts it back at the head of free list da38.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern void *D_8011DA34;
extern void *D_8011DA38[];
extern u16 D_8011DA84[];
extern u16 D_8011DA88;
extern u16 D_8011DA8A;

void Asteroid_FreeNode(void *arg0) {
    s16 kind;
    void *next;
    void *prev;

    D_8011DA84[0] -= 1;
    kind = FIELD(arg0, s16, 0x54);
    if (kind == 0) {
        D_8011DA88 -= 1;
    } else if (kind == 1) {
        D_8011DA8A -= 1;
    }
    prev = FIELD(arg0, void *, 0x64);
    next = FIELD(arg0, void *, 0x60);
    if (prev != NULL) {
        if (next != NULL) {
            FIELD(prev, void *, 0x60) = next;
            FIELD(next, void *, 0x64) = prev;
        } else {
            FIELD(prev, void *, 0x60) = NULL;
        }
    } else if (next != NULL) {
        FIELD(next, void *, 0x64) = NULL;
        D_8011DA34 = next;
    } else {
        D_8011DA34 = NULL;
    }
    FIELD(arg0, void *, 0x60) = D_8011DA38[0];
    FIELD(D_8011DA38[0], void *, 0x64) = arg0;
    D_8011DA38[0] = arg0;
}
