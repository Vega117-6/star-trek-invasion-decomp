#include "common.h"
/** Ship_GetHullPointToward @ 0x800B3F80 (GAME.OVL) [confirmed]
 * Read: uses table 8005c9b0/8005c9b8[type*100], direction in local space with ApplyTransposeMatrixLV, switch on
 * the axis (0..5), grid indices in 8011d748/d74a, then Ship_TransformHullPoint (grid stride 0x11 verified).
 */

typedef struct HullDef {
    s16 kind;
    u16 size;
} HullDef;

typedef struct HullEntry {
    HullDef *def;
    u8 pad[96];
} HullEntry;

extern HullEntry D_8005C9B8[];
extern HullDef *D_8011D750;
extern u8 *D_8011D754;
extern s32 D_8011D74C;
extern s16 D_8011D74A[];
extern s16 D_8011D748[];

void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
s32 ratan2(s32 y, s32 x);
void Ship_TransformHullPoint(s32 a);

void Ship_GetHullPointToward(u8 *ship, s32 *pos, s32 a2, s32 a3, s32 a4) {
    s32 v[3];
    s32 sh, d;
    s32 x, y, z, q;
    s32 h, t, r;
    HullDef *def;

    def = D_8005C9B8[*(s16 *)(ship + 0x160)].def;
    D_8011D750 = def;
    if (def != 0) {
        D_8011D754 = ship;
        sh = (s8)ship[0xD] >= 0 ? (s8)ship[0xD] : -(s8)ship[0xD];
        D_8011D74C = sh;
        v[0] = pos[0] - *(s32 *)(ship + 0x14);
        v[1] = pos[1] - *(s32 *)(ship + 0x18);
        v[2] = pos[2] - *(s32 *)(ship + 0x1C);
        if ((s8)ship[0xD] >= 0) {
            v[0] = v[0] >> sh;
            v[1] = v[1] >> sh;
            v[2] = v[2] >> sh;
        } else {
            v[0] = v[0] << sh;
            v[1] = v[1] << sh;
            v[2] = v[2] << sh;
        }
        ApplyTransposeMatrixLV(ship + 0x10C, v, v);
        switch (D_8011D750->kind) {
        case 0:
            z = v[0]; x = v[1]; y = v[2];
            break;
        case 1:
            z = v[0]; x = v[2]; y = v[1];
            break;
        case 2:
            z = v[2]; x = v[0]; y = v[1];
            break;
        case 3:
            z = v[1]; x = v[0]; y = v[2];
            break;
        case 4:
            z = v[1]; x = v[2]; y = v[0];
            break;
        case 5:
            z = v[2]; x = v[1]; y = v[0];
            break;
        default:
            z = 0; x = 0; y = 0;
            break;
        }
        h = (s16)D_8011D750->size >> 1;
        if (z <= -h) {
            D_8011D74A[0] = 16;
        } else if (z >= h) {
            D_8011D74A[0] = 0;
        } else if (z >= 0) {
            s16 *p;
            t = (z << 11) / h;
            p = D_8011D74A;
            { s32 k = 8; do { } while (0); q = t >> 8; q = k - q; }
            *p = q;
            if ((t & 0xFF) < 0x80) {
                *p = q - 1;
            }
        } else {
            t = ((z >= 0 ? z : -z) << 11) / h;
            q = t >> 8;
            D_8011D74A[0] = q + 8;
            if ((t & 0xFF) > 0x80) {
                D_8011D74A[0] = q + 9;
            }
        }
        D_8011D748[0] = ratan2(x, y) >> 8;
        if (D_8011D748[0] < 0) {
            D_8011D748[0] = D_8011D748[0] + 16;
        }
        D_8011D748[0] = D_8011D748[0] - a3;
        D_8011D748[1] = D_8011D748[1] - a4;
        if (D_8011D748[0] < 0) {
            D_8011D748[0] = 0;
        }
        if (D_8011D748[0] >= 16) {
            D_8011D748[0] = 15;
        }
        if (D_8011D748[1] < 0) {
            D_8011D748[1] = 0;
        }
        if (D_8011D748[1] > 16) {
            D_8011D748[1] = 16;
        }
        Ship_TransformHullPoint(a2);
    }
}
