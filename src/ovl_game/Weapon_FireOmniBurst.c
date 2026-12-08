#include "common.h"
/** Weapon_FireOmniBurst @ 0x800FB7C0 (GAME.OVL) [confirmed]
 * Read: 4 tetrahedron vertices (80119FF8,8011A000,8011A008,8011A010) plus 4 faces subdivided at level 2 = 4+4*13
 * fragments Proj_SpawnClass5(id 0x1C); called from Weapon_UpdateProjectileEntity (id 0x14 with 0x80000, loaded
 * trilithium mine).
 */

extern void Proj_SpawnClass5(s32 owner, void *vertex, s32 count);
extern void Weapon_FireSubdividedTriangle(void *a, void *b, void *c, s32 depth, s32 owner);
extern u8 D_80119FF8[];

void Weapon_FireOmniBurst(s32 arg0) {
    u8 *v0;
    u8 *v1;
    u8 *v2;
    u8 *v3;
    s32 origin;

    origin = arg0 + 0x14;
    v0 = D_80119FF8;
    Proj_SpawnClass5(origin, v0, 0x1C);
    v1 = v0 + 8;
    Proj_SpawnClass5(origin, v1, 0x1C);
    v2 = v0 + 0x10;
    Proj_SpawnClass5(origin, v2, 0x1C);
    v3 = v0 + 0x18;
    Proj_SpawnClass5(origin, v3, 0x1C);
    Weapon_FireSubdividedTriangle(v0, v1, v2, 2, arg0);
    Weapon_FireSubdividedTriangle(v0, v1, v3, 2, arg0);
    Weapon_FireSubdividedTriangle(v0, v2, v3, 2, arg0);
    Weapon_FireSubdividedTriangle(v1, v2, v3, 2, arg0);
}
