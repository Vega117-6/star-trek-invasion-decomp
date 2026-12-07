/** Obj_SetAnimTrackMode @ 0x800AA168 (GAME.OVL) [confirmed]
 * Writes into the 8-byte entry the code at +0 (mode 0=0x21, 1=0x22 with +4=0x700, 2=0x28) and the value param_3
 * at +6; called only by Obj_SetAnimTrackA/B.
 */
#include "common.h"

typedef struct { s32 mode; s16 b; s16 c; } Track;
void Obj_SetAnimTrackMode(Track *t, s32 kind, s16 v) {
    if (kind == 0) {
        t->mode = 0x21;
        t->c = v;
        t->b = 0;
    } else if (kind == 1) {
        t->mode = 0x22;
        t->c = v;
        t->b = 0x700;
    } else if (kind == 2) {
        t->mode = 0x28;
        t->c = v;
        t->b = 0;
    }
}
