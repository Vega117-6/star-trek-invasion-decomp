/** Ai_FinishOrder @ 0x800984B4 (GAME.OVL) [confirmed]
 * Order finished: restores ext+0x184/0x186 from the type, frees the slot (+2=0), ext+0x70--; with an empty queue
 * (and not a stationary/cockpit player) sets ext+0x2C = current speed<<8, ext+0x28 = 0 and obj+0x48 =
 * Ai_UpdateIdle (the ship brakes and stops); otherwise walks the queue and sets 0x200000 again. 24+ callers.
 */
#include "common.h"

struct Slot { u8 p[2]; u8 f2; u8 q[0x21]; };
typedef struct Ship { u8 pad0[0x28]; s32 f28; s32 f2C; u8 pad30[0x2C]; struct Slot *buf5C; u8 b60[0x10]; s16 count; u8 pad72[8]; s16 slot; u8 pad7C[0x4C]; s16 type; u8 padCA[0xBA]; u16 w184; u16 w186; } Ship;
typedef struct Obj { Ship *ship; u8 pad4[8]; s8 c; u8 padD[0x3B]; void *fn48; u8 pad4C[0xB0]; s32 flags; } Obj;
typedef struct Type { u8 pad[0x18]; u16 a; u16 b; u8 pad1C[0x28]; } Type;
extern u8 *D_8011C2FC;
extern s16 D_80058DDE[];
extern Obj *D_80115ED4;
extern Obj *D_80115ED8;
extern s16 D_8011E164;
extern void Ai_UpdateIdle();
extern s32 Obj_GetSpeed(Obj *);
extern void Ai_ClearOrderFlags(Obj *);

void Ai_FinishOrder(Obj *o) {
    Type *t;
    s32 i;
    if (o->c != 0) {
        t = (Type *)(D_8011C2FC + o->ship->type * 0x44);
        o->ship->w184 = t->a;
        o->ship->w186 = t->b;
        i = o->ship->slot;
        { struct Slot *p = o->ship->buf5C; p = p + i; p->f2 = 0; }
        o->ship->count--;
        if (o->ship->count < 0) o->ship->count = 0;
        if (o->ship->count != 0) {
            for (i = 0; i < o->ship->count; i++) {
                o->ship->b60[i] = o->ship->b60[i + 1];
            }
            D_80058DDE[0] = 1;
            o->flags |= 0x200000;
        } else if (((o != D_80115ED4 && o != D_80115ED8) || D_8011E164 != 0) && !(o->flags & 0x1000)) {
            o->ship->f2C = Obj_GetSpeed(o) << 8;
            o->ship->f28 = 0;
            o->fn48 = Ai_UpdateIdle;
        }
    }
    Ai_ClearOrderFlags(o);
}
