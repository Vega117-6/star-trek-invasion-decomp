#include "common.h"
/** Borg_ComputeContactPoint @ 0x800CE91C (GAME.OVL) [confirmed]
 * Brings the contact point 8011d7b8 (local to the node) into world coordinates (matrix 80117144+0x59c, node
 * offset, scale shift obj+0xD, object matrix and position) and rotates the normal 8011d880 with MulMatrix0; sole
 * caller 800cea70.
 */

typedef struct { s32 x, y, z, pad; } BVec;

extern void ApplyMatrixLV(void *m, void *v, void *out);
extern void MulMatrix0(void *a, void *b, void *out);
extern u8 *D_80117144;
extern BVec D_8011D7B8;
extern s32 D_8011D880[];

void Borg_ComputeContactPoint(s8 *ship, s32 *offset)
{
    s32 m[8];

    ApplyMatrixLV(D_80117144 + 0x59C, &D_8011D7B8, &D_8011D7B8);
    D_8011D7B8.x += offset[0];
    D_8011D7B8.y += offset[1];
    D_8011D7B8.z += offset[2];
    D_8011D7B8.x <<= ship[0xD];
    D_8011D7B8.y <<= ship[0xD];
    D_8011D7B8.z <<= ship[0xD];
    ApplyMatrixLV(ship + 0x10C, &D_8011D7B8, &D_8011D7B8);
    D_8011D7B8.x += *(s32 *)(ship + 0x14);
    D_8011D7B8.y += *(s32 *)(ship + 0x18);
    D_8011D7B8.z += *(s32 *)(ship + 0x1C);
    MulMatrix0(ship + 0x10C, D_80117144 + 0x59C, m);
    ApplyMatrixLV(m, D_8011D880, D_8011D880);
}
