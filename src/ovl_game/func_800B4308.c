#include "common.h"
/** Ship_TransformHullPoint @ 0x800B4308 (GAME.OVL) [confirmed]
 * Read: reads the grid vertex 8011d750 + (row*0x11+col)*4, ApplyMatrix with ship matrix +0x10c on table
 * 8005c4d8, scale with shift +0xd; callers Ship_GetHullPointToward, Tractor_UpdateShipLink,
 * Tractor_DrawShipLink.
 */

typedef struct Ship {
    u8 pad0[0xD];
    s8 sign;
    u8 pad0E[0xFE];
    u8 matrix[0x54];
    s16 type;
} Ship;
typedef struct HullEntry { u8 pad0[4]; s16 vertex; s16 part; } HullEntry;
typedef struct TypeInfo { s16 base; u8 pad[98]; } TypeInfo;
typedef struct PartInfo { u8 **data; s32 pad; } PartInfo;
extern s16 D_8011D74A;
extern s16 D_8011D748;
extern volatile s32 D_8011D74C;
extern u8 *D_8011D750;
extern Ship *D_8011D754;
extern TypeInfo D_8005C9F8[];
extern PartInfo D_8005C4D8[];
extern void ApplyMatrix(void *m, void *v, s32 *out);
void Ship_TransformHullPoint(s32 *out) {
    s32 vec[3];
    s32 row = D_8011D74A;
    u8 *base = D_8011D750;
    s32 col = D_8011D748;
    Ship *ship = D_8011D754;
    HullEntry *e = (HullEntry *)(base + (row * 17 + col) * 4);
    s32 part = e->part;
    ApplyMatrix(ship->matrix, (u8 *)*D_8005C4D8[D_8005C9F8[ship->type].base + part].data + e->vertex * 8, vec);
    *out = vec[0];
    *(s32 *)((u8 *)out + 4) = vec[1];
    *(s32 *)((u8 *)out + 8) = vec[2];
    if (D_8011D754->sign >= 0) {
        *out <<= D_8011D74C;
        *(s32 *)((u8 *)out + 4) <<= D_8011D74C;
        *(s32 *)((u8 *)out + 8) <<= D_8011D74C;
    } else {
        *out >>= D_8011D74C;
        *(s32 *)((u8 *)out + 4) >>= D_8011D74C;
        *(s32 *)((u8 *)out + 8) >>= D_8011D74C;
    }
}
