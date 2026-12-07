/** Script_Cmd_SpawnBackdropObject @ 0x800A0F64 (GAME.OVL) [confirmed]
 * Command 10 (8 args), only if the object has no entity: class 9 -> Mission_SpawnBackdropObjectClass9(arg1..3),
 * otherwise Mission_SpawnBackdropObject(arg1..7, arg5 clamped to 0..3); then +0x20 |= 4 and clears bit 1.
 * Creates background planets/suns (Normal Planet..). 21 uses/16 files.
 */
#include "common.h"

typedef struct ShipType { u8 pad0[0xA]; s16 kind; u8 pad1[0x38]; } ShipType;
typedef struct Obj { u8 pad0[0x1A]; u8 typeIndex; u8 pad1; s32 state; u8 flags; } Obj;
extern ShipType *D_8011C2FC;
void Mission_NopPreSpawnHook(Obj *obj, s32 mode);
void Backdrop_SpawnClass9(Obj *obj, s32 a, s32 b, s32 c);
void Backdrop_Spawn(Obj *obj, s32 a, s32 b, s32 c, s32 d, u32 e, s32 f, s32 g);

s32 Script_Cmd_SpawnBackdropObject(void *ctx, s32 *args) {
    Obj *obj;
    s32 a, b, c, d, f, g;
    u32 e;
    ShipType *type; u32 zero = 0;

    obj = (Obj *)*args; args++;
    a = *args; args++;
    b = *args; args++;
    c = *args; args++;
    d = *args; args++;
    e = *args; args++;
    f = args[0];
    g = args[1];
    if (obj->state == 0) {
        type = &D_8011C2FC[obj->typeIndex];
        if (type->kind == 10) {
            Mission_NopPreSpawnHook(obj, 10);
        } else if (type->kind == 3) {
            Mission_NopPreSpawnHook(obj, 3);
        } else {
            Mission_NopPreSpawnHook(obj, 9);
        }
        if (e >= 4) { e = zero; }
        if (type->kind == 9) {
            Backdrop_SpawnClass9(obj, a, b, c);
        } else {
            Backdrop_Spawn(obj, a, b, c, d, e, f, g);
        }
        obj->flags |= 4;
        if (obj->flags & 1) {
            obj->flags ^= 1;
        }
    }
    return 1;
}
