/** Proj_SpawnClass5 @ 0x800728F8 (GAME.OVL) [confirmed]
 * Calls Proj_SpawnAt with class 5, velocity from weapon table g8011c308+type*0x34+4, lifetime (+0x14)*0x1e; sets
 * descriptor +0x6c=g80118ad8, orientation Math_MatrixFromDirection(+0x18) and callback +0x54=stub 80030514;
 * callers Weapon_FireOmniBurst and Weapon_FireSubdividedTriangle.
 */
#include "common.h"

extern u8 *D_8011C308;
extern s32 D_80118AD8;
extern s32 Callback_Nop;
extern u8 *Proj_SpawnAt(void *, s32 *, s32, u16, s32, s32);
extern void Math_MatrixFromDirection(void *, s32 *);

void *Proj_SpawnClass5(void *arg0, s16 *arg1, s32 arg2) {
    s32 pos[3];
    u8 *temp_v1;
    u8 *temp_v0;

    pos[0] = arg1[0];
    pos[1] = arg1[1];
    pos[2] = arg1[2];
    temp_v1 = D_8011C308 + arg2 * 0x34;
    temp_v0 = Proj_SpawnAt(arg0, pos, 5, *(u16 *)(temp_v1 + 0x4), arg2, *(u16 *)(temp_v1 + 0x14) * 0x1E);
    if (temp_v0 != NULL) {
        *(void **)(temp_v0 + 0x6C) = &D_80118AD8;
        Math_MatrixFromDirection(temp_v0 + 0x18, pos);
        *(void **)(temp_v0 + 0x54) = &Callback_Nop;
    }
    return temp_v0;
}
