/** Tractor_GetEmitterPos @ 0x800E0C20 (GAME.OVL) [confirmed]
 * Called from Tractor_UpdateBeamEnd: in inside view (80058c98+0x98==0) the camera matrix +0x58 onto 8011887c,
 * otherwise the matrix param_2+0x1c on structure offset +8; then adds the ship position (camera +8 or object
 * +0x14).
 */
#include "common.h"

typedef struct Vec3 { s32 x, y, z; } Vec3;
typedef struct Info {
    u8 pad[0x14];
    s32 x, y, z;
} Info;
typedef struct Tgt {
    s32 pad0;
    Info *info;
    s32 mat[1];
} Tgt;
typedef struct Player {
    s32 pad0;
    s32 info;
    s32 x, y, z;
    u8 pad1[0x44];
    s32 mat[1];
    u8 pad2[0x3C];
    s16 flag;
} Player;

typedef struct PlayerGlobal { Player *p; } PlayerGlobal;
extern PlayerGlobal D_80058C98;
extern s32 D_8011887C[];
void ApplyMatrix();

void Tractor_GetEmitterPos(Tgt *tgt, u8 *owner, Vec3 *out) {
    s32 ti, pi;
    if ((*(Player * volatile *)&D_80058C98.p)->flag == 0) {
        ApplyMatrix(D_80058C98.p->mat, D_8011887C, out);
        ti = (s32)tgt->info;
        pi = D_80058C98.p->info;
        if (pi == ti) {
            out->x += D_80058C98.p->x;
            out->y += D_80058C98.p->y;
            out->z += D_80058C98.p->z;
            return;
        }
    } else {
        ApplyMatrix(owner + 0x1C, tgt->mat, out);
    }
    out->x += tgt->info->x;
    out->y += tgt->info->y;
    out->z += tgt->info->z;
}
