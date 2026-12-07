/** Proj_FlushDeleted @ 0x800721B4 (GAME.OVL) [confirmed]
 * For the g8011a498 pointers in the deferred queue g8011a1f0, unlinks the element from the global list
 * (+0x64/+0x68) and from the class list (+0x5c/+0x60, head g8011a49c[byte +2]), puts it at the head of the free
 * list g8011a1e8 and decrements g8011a1ec; called by Collision_UpdateAll and Proj_ShutdownPool.
 */
#include "common.h"

typedef struct Proj {
    u8 pad0[2];
    u8 type;
    u8 pad3[0x59];
    struct Proj *typePrev;
    struct Proj *typeNext;
    struct Proj *prev;
    struct Proj *next;
} Proj;

extern s32 D_8011A1E4;
extern s32 D_8011A498[];

#define POOL ((s32 *)D_8011A498)
#define ACTIVE_HEAD (((Proj **)POOL)[-0xAD])
#define FREE_HEAD (((Proj **)POOL)[-0xAC])
#define FREE_COUNT (POOL[-0xAB])
#define DELETED(i) (((Proj **)POOL)[-0xAA + (i)])
#define TYPE_HEAD(t) (((Proj **)POOL)[1 + (t)])

void Proj_FlushDeleted(void) {
    s32 i;
    Proj *p;

    for (i = 0; i < D_8011A498[0]; i++) {
        p = DELETED(i);
        if (p->prev != NULL && p->next != NULL) {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        } else if (p->next != NULL) {
            p->next->prev = NULL;
            ACTIVE_HEAD = p->next;
        } else if (p->prev != NULL) {
            p->prev->next = NULL;
        } else {
            D_8011A1E4 = 0;
        }
        if (p->typePrev != NULL && p->typeNext != NULL) {
            p->typePrev->typeNext = p->typeNext;
            p->typeNext->typePrev = p->typePrev;
        } else if (p->typeNext != NULL) {
            p->typeNext->typePrev = NULL;
            TYPE_HEAD(p->type) = p->typeNext;
        } else if (p->typePrev != NULL) {
            p->typePrev->typeNext = NULL;
        } else {
            TYPE_HEAD(p->type) = NULL;
        }
        p->next = FREE_HEAD;
        FREE_HEAD = p;
        FREE_COUNT--;
    }
    D_8011A498[0] = 0;
}
