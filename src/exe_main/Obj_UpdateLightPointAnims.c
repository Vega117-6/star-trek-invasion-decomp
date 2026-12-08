#include "common.h"
/** Obj_UpdateLightPointAnims @ 0x8001A54C (SLUS_009.24) [confirmed]
 * same flag 1/2/8 state machine as Obj_UpdateTextureAnims, on the array obj+0x150 (short value +4 between 0 and
 * 0x700, no rewrite); Obj_DrawLightPoints reads that value (>>8) as the light point intensity; the model count
 * is 0x8005C9F2.
 */

typedef struct LightAnim {
    s32 flags;
    s16 value;
    s16 speed;
} LightAnim;

typedef struct LightAnimList {
    s32 count;
    LightAnim *anims;
} LightAnimList;

typedef struct LightObj {
    u8 pad[0x150];
    LightAnimList *lights;
} LightObj;

void Obj_UpdateLightPointAnims(LightObj *obj) {
    LightAnimList *list;
    LightAnim *a;
    s32 i;

    list = obj->lights;
    if (list == 0) {
        return;
    }
    a = list->anims;
    for (i = 0; i < obj->lights->count; a++, i++) {
        if (a->flags & 0x20) {
            a->flags &= ~0x20;
        }
        if (!(a->flags & 0x10)) {
            if (a->flags & 1) {
                a->value += (u16)a->speed;
                if (a->value >= 0x700) {
                    a->value = 0x700;
                    a->flags = 0x10;
                }
            } else if (a->flags & 2) {
                a->value -= (u16)a->speed;
                if (a->value <= 0) {
                    a->value = 0;
                    a->flags = 0x10;
                }
            } else if (a->flags & 8) {
                if (a->speed < 0) {
                    a->value += a->speed >> 1;
                    if (a->value <= 0) {
                        a->value = 0;
                        { s32 t = a->speed; a->speed = -t; }
                    }
                } else {
                    a->value += (u16)a->speed;
                    if (a->value >= 0x700) {
                        a->value = 0x700;
                        { s32 t = a->speed; a->speed = -t; }
                    }
                }
            }
            a->flags |= 0x20;
        }
    }
}
