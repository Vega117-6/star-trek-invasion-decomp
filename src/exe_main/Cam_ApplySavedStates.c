/** Cam_ApplySavedStates @ 0x8001F16C (SLUS_009.24) [confirmed]
 * The flag 8005B470+i*0x5C is set by Cutscene_Start and Cutscene_End (and other functions that use
 * Cam_SaveState); it answers open item 4 in docs/engine.md. Applies the saved target, pos, up, matrix and mode
 * to camera 8005B538+i*0xB0 and clears the flag.
 */
#include "common.h"

typedef struct CamOwner {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad20[0xF4 - 0x20];
    s16 fF4;
} CamOwner;

typedef struct CamSaved {
    s16 valid;
    s16 pad2;
    CamOwner *owner;
    u8 vec8[0x10];
    u8 vec18[0x10];
    u8 vec28[0x10];
    u8 mat38[0x20];
    u16 mode;
    u8 pad5A[2];
} CamSaved;

typedef struct Cam {
    CamOwner *owner;
    u8 pad4[4];
    s32 pos[3];
    u8 pad14[4];
    u8 vec18[0x10];
    s32 v28;
    s32 v2C;
    s32 v30;
    u8 pad34[4];
    u8 vec38[0x10];
    s32 neg[3];
    u8 pad54[4];
    u8 mat58[0x20];
    u8 mat78[0x20];
    u16 mode98;
    s16 s9A;
    s16 s9C;
    s16 s9E;
    u8 padA0[0x10];
} Cam;

extern CamSaved D_8005B470[];
extern Cam D_8005B538[];

void Math_CopyVector(void *, void *);
void Math_CopyMatrixRot(void *, void *);
void ApplyMatrixLV(void *, void *, void *);
void Obj_ResetLodCounters(s32);
void Cam_StorePrevious(void *);

void Cam_ApplySavedStates(void) {
    s32 i;
    CamSaved *saved;
    Cam *cam;
    void *mat;
    u16 mode;

    for (i = 0; i < 2; i++) {
        cam = &D_8005B538[i];
        saved = &D_8005B470[i];
        if (saved->valid != 0) {
            saved->valid = 0;
            cam->owner = saved->owner;
            Math_CopyVector(saved->vec8, cam->pos);
            Math_CopyVector(saved->vec18, cam->vec38);
            if (cam->owner != 0) {
                cam->neg[0] = -*(s16 *)((u8 *)cam->owner + 0x10E);
                cam->neg[1] = -*(s16 *)((u8 *)cam->owner + 0x114);
                cam->neg[2] = -*(s16 *)((u8 *)cam->owner + 0x11A);
                cam->owner->fF4 = 0;
            } else {
                Math_CopyVector(saved->vec28, cam->neg);
            }
            mat = cam->mat58;
            Math_CopyMatrixRot(saved->mat38, mat);
            mode = saved->mode;
            cam->mode98 = mode;
            if ((s16)mode == 1) {
                ApplyMatrixLV((u8 *)cam->owner + 0x10C, cam->vec38, cam->pos);
                cam->pos[0] += cam->owner->pos[0];
                cam->pos[1] += cam->owner->pos[1];
                cam->pos[2] += cam->owner->pos[2];
            }
            cam->s9A = 0;
            cam->s9E = 0x5A;
            cam->s9C = 0x5A;
            Math_CopyMatrixRot(mat, cam->mat78);
            Math_CopyVector(cam->pos, cam->vec18);
            cam->v30 = 0;
            cam->v2C = 0;
            cam->v28 = 0;
            Obj_ResetLodCounters(i);
        }
        Cam_StorePrevious(cam);
    }
}
