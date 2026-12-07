/** Cutscene_UpdateCameraMatrix @ 0x8009BD24 (GAME.OVL) [guessed]
 * Computes only the orientation for MODE 4 (cam+0x98==4): path = linear interpolation of the 9 elements between
 * R(rot start_obj) and R(rot end_obj) (rot of the record, Math_RotateMatrixYXZ), then Math_OrthonormalizeMatrix;
 * fixed camera = entity matrix or R(rot) of the record, or LookAt toward the target without entity. Not called
 * in modes 2 and 3 (Cam_Update does them). docs/cutscenes.md 3.6
 */
#include "common.h"

typedef struct Vec3 { s32 x, y, z; } Vec3;

typedef struct Target {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad1[0x10C - 0x20];
    s16 m[9];
} Target;

typedef struct CamNode {
    u16 first;
    u16 pad2;
    u16 second;
    u16 pad6;
    s32 x, y, z;
    u16 rx, ry, rz;
    u16 pad1a;
    Target *target;
} CamNode;

typedef struct Cam {
    u8 pad0[0x58];
    s16 m[9];
    u8 pad1[0x98 - 0x6A];
    s16 mode;
} Cam;

typedef struct KeyFrame {
    u8 pad0[0x14];
    u16 rx, ry, rz;
    u8 pad1[0x24 - 0x1A];
} KeyFrame;

extern Cam *D_80058C98[];
extern s16 D_8011C538;
extern CamNode *D_8011C438;
extern CamNode *D_8011C43C;
extern KeyFrame *D_8011C2DC;
extern s16 D_8011C318[];
extern s16 D_8011C338[];
extern s32 D_80056AA0;
extern volatile s32 D_8011C428;

extern void Math_NormalizeVector(Vec3 *, Vec3 *);
extern void Math_LookAtMatrix(Vec3 *, Vec3 *, s16 *);
extern void Math_SetIdentityMatrix(s16 *);
extern void Math_RotateMatrixYXZ(s16 *, s32, s32, s32);
extern void Math_CopyMatrixRot(s16 *, s16 *);
extern void Math_OrthonormalizeMatrix(s16 *);

#define LERP(i) *(s16 *)((u8 *)D_80058C98[0] + 0x58 + (i) * 2) = D_8011C318[i] + ((D_8011C338[i] - D_8011C318[i]) * speed) / D_8011C428

void Cutscene_UpdateCameraMatrix(void) {
    Vec3 dir;
    Vec3 up;


    CamNode *a;
    KeyFrame *k;
    KeyFrame *k2;
    s32 speed;

    if (D_80058C98[0]->mode == 4) {
        if (D_8011C538 == 1) {
            if (D_8011C438->target && D_8011C43C) {
                dir.x = D_8011C43C->x - D_8011C438->target->x;
                dir.y = D_8011C43C->y - D_8011C438->target->y;
                dir.z = D_8011C43C->z - D_8011C438->target->z;
                Math_NormalizeVector(&dir, &dir);
                up.x = -D_8011C438->target->m[1];
                up.y = -D_8011C438->target->m[4];
                up.z = -D_8011C438->target->m[7];
                Math_LookAtMatrix(&dir, &up, D_80058C98[0]->m);
            } else if ((*(CamNode *volatile *)&D_8011C438) && D_8011C43C) {
                dir.x = D_8011C43C->x - D_8011C438->x;
                dir.y = D_8011C43C->y - D_8011C438->y;
                dir.z = D_8011C43C->z - D_8011C438->z;
                Math_NormalizeVector(&dir, &dir);
                Math_SetIdentityMatrix(D_80058C98[0]->m);
                Math_RotateMatrixYXZ(D_80058C98[0]->m, D_8011C43C->rx, D_8011C43C->ry, D_8011C43C->rz);
                up.x = -D_80058C98[0]->m[1];
                up.y = -D_80058C98[0]->m[4];
                up.z = -D_80058C98[0]->m[7];
                Math_LookAtMatrix(&dir, &up, D_80058C98[0]->m);
            } else if (D_8011C438->target) {
                Math_CopyMatrixRot(D_8011C438->target->m, D_80058C98[0]->m);
            } else {
                Math_SetIdentityMatrix(D_80058C98[0]->m);
                Math_RotateMatrixYXZ(D_80058C98[0]->m, D_8011C438->rx, D_8011C438->ry, D_8011C438->rz);
            }
        } else {
            a = D_8011C438;
            k = D_8011C2DC + a->first;
            Math_SetIdentityMatrix(D_8011C318);
            Math_RotateMatrixYXZ(D_8011C318, k->rx, k->ry, k->rz);
            k2 = D_8011C2DC + a->second;
            Math_SetIdentityMatrix(D_8011C338);
            Math_RotateMatrixYXZ(D_8011C338, k2->rx, k2->ry, k2->rz);
            speed = D_80056AA0;
            LERP(0);
            LERP(3);
            LERP(6);
            LERP(1);
            LERP(4);
            LERP(7);
            LERP(2);
            LERP(5);
            LERP(8);
            Math_OrthonormalizeMatrix(D_80058C98[0]->m);
        }
    }
}
