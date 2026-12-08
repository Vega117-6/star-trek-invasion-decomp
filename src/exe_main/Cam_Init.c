#include "common.h"
/** Cam_Init @ 0x8001EEF4 (SLUS_009.24) [confirmed]
 * Cam_Init(target, cam): +0=+4=target, +0x9A=0, identity matrix, mode +0x98=1, +0xA0=0x5A, +0xA2=0x14, zoom
 * +0xAA=+0xAC=0x1000, H +0xA8=*0x8005C370; then Cam_SnapToTarget, Cam_Update, Cam_StorePrevious.
 */

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK Cam_SnapToTarget(void *);                   /* extern */
M2C_UNK Cam_StorePrevious(void *);                  /* extern */
M2C_UNK Cam_Update(void *);                         /* extern */
M2C_UNK Math_SetIdentityMatrix(s32);                /* extern */
extern u16 D_8005C370;

void Cam_Init(s32 arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0) = arg0;
    M2C_FIELD(arg1, s16 *, 0x9A) = 0;
    M2C_FIELD(arg1, s32 *, 4) = arg0;
    Math_SetIdentityMatrix(arg1 + 0x58);
    M2C_FIELD(arg1, u16 *, 0xA0) = 0x5AU;
    M2C_FIELD(arg1, s16 *, 0x98) = 1;
    M2C_FIELD(arg1, s32 *, 0x10) = 0;
    M2C_FIELD(arg1, s32 *, 0xC) = 0;
    M2C_FIELD(arg1, s32 *, 8) = 0;
    M2C_FIELD(arg1, s16 *, 0xA2) = 0x14;
    M2C_FIELD(arg1, u16 *, 0x9E) = (u16) M2C_FIELD(arg1, u16 *, 0xA0);
    M2C_FIELD(arg1, u16 *, 0x9C) = (u16) M2C_FIELD(arg1, u16 *, 0xA0);
    M2C_FIELD(arg1, u16 *, 0xA8) = (u16) D_8005C370;
    M2C_FIELD(arg1, s16 *, 0xAA) = 0x1000;
    M2C_FIELD(arg1, s16 *, 0xAC) = 0x1000;
    Cam_SnapToTarget(arg1);
    Cam_Update(arg1);
    Cam_StorePrevious(arg1);
}
