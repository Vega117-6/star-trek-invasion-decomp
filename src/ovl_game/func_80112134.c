/** Carrier_LaunchFighterFromBay @ 0x80112134 (GAME.OVL) [confirmed]
 * If Ship_HasHardpointAmmo(ship,9) creates with Mission_SpawnObjectAt the string KJ FIGHTER 2 at hardpoint point
 * type 9 N, assigns the player ship as target (80058c98+4), copies the ship matrix +0x10c..0x128 with
 * +0x110/+0x116/+0x11c negated and saves in 8011fce8[N].
 */
#include "common.h"

typedef struct V4 { s32 a, b, c, d; } V4;
typedef struct Ship {
    u8 pad[0x10C];
    V4 w[2];
} Ship;
typedef struct Fighter {
    u8 pad[0x110];
    u16 h110;
    u8 pad112[4];
    u16 h116;
    u8 pad118[4];
    u16 h11C;
} Fighter;
typedef struct Obj { u8 pad[0x1C]; Fighter *ai; } Obj;
typedef struct Cur { s32 pad; s32 target; } Cur;
extern s32 Ship_HasHardpointAmmo(Ship *ship, s32 type);
extern void Ship_GetNthHardpointOfType(Ship *ship, s32 a, s32 type, s32 *out, s32 bay, s32 one);
extern void Ship_LocalToWorldScaled(Ship *ship, s32 *in, s32 *out, s32 one);
extern Obj *Mission_SpawnObjectAt(void *def, s32 *pos);
extern void Ai_AssignTarget(Fighter *ai, s32 target);
extern void Mem_Free(void *p);
extern s32 D_8006CFCC[];
extern Obj *D_8011FCE8[];
extern Cur *D_80058C98;

s32 Carrier_LaunchFighterFromBay(Ship *ship, s32 arg1, s32 bay) {
    s32 pos[3];
    Obj *obj;
    s32 result = 0;

    if (Ship_HasHardpointAmmo(ship, 9) != 0) {
        Ship_GetNthHardpointOfType(ship, arg1, 9, pos, bay, 1);
        Ship_LocalToWorldScaled(ship, pos, pos, 1);
        obj = Mission_SpawnObjectAt(D_8006CFCC, pos);
        Ai_AssignTarget(obj->ai, D_80058C98->target);
        {
            Ship *dst = (Ship *)obj->ai;
            dst->w[0] = ship->w[0];
            dst->w[1] = ship->w[1];
        }
        obj->ai->h110 = -obj->ai->h110;
        obj->ai->h116 = -obj->ai->h116;
        obj->ai->h11C = -obj->ai->h11C;
        if (D_8011FCE8[bay] != 0) {
            Mem_Free(D_8011FCE8[bay]);
        }
        D_8011FCE8[bay] = obj;
        result = 1;
    }
    return result;
}
