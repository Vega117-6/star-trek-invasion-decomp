#include "common.h"
/** Ai_CollectAttackCandidate @ 0x800A6D38 (GAME.OVL) [confirmed]
 * Callback per entity: discards those with no entity, class obj+0xC == 0, ext+0x168 != 0 (suspended) or
 * +0xFC&0x10 (hidden); keeps the nearest (Ship_GetDistance from ship 8011D5D0) or, with the flag, appends it to
 * 8011D5D8 (count 8011D610).
 */

typedef struct Model { u8 pad[0x168]; s32 f168; } Model;
typedef struct Ship {
    Model *model;
    u8 pad04[0x8];
    s8 active;
    u8 pad0D[0xF];
    struct Ship *target;
    u8 pad20[0xDC];
    u32 flags;
} Ship;

extern s32 Ship_GetDistance(void *, void *);
extern s32 D_8011D610;
extern Ship **D_8011D5D8;
extern Ship *D_8011D5D0;
extern s32 D_8011D5CC;
extern Ship *D_8011D5D4;

s32 Ai_CollectAttackCandidate(Ship *ship, s32 *collect) {
    Ship *target;
    s32 mode;
    s32 dist;
    s32 idx;
    Ship **list;

    target = ship->target;
    mode = *collect;
    if (target != 0 && target->active != 0 && target->model->f168 == 0 && (target->flags & 0x10) == 0) {
        if (mode != 0) {
            idx = D_8011D610;
            list = D_8011D5D8;
            list[idx] = target;
            D_8011D610 = idx + 1;
        } else {
            dist = Ship_GetDistance(D_8011D5D0->target, target);
            if (dist < D_8011D5CC) {
                D_8011D5CC = dist;
                D_8011D5D4 = ship->target;
            }
        }
    }
    return 1;
}
