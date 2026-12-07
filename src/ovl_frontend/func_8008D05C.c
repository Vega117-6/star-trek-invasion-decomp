/** MissionSelect_StartZoom @ 0x8008D05C (FRONTEND.OVL) [confirmed]
 * Read: state 3 (0x800AF570), camera parameters of the animation (0x800AF5AC..0x800AF540, 0x800AF518) and sound
 * 0xD5; called from Screen_MissionSelect_Handler when X is pressed.
 */
#include "common.h"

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

M2C_UNK Snd_Play(M2C_UNK, M2C_UNK);                 /* extern */
extern s32 D_800AF514;
extern s32 D_800AF518;
extern s32 D_800AF51C;
extern s32 D_800AF520;
extern s32 D_800AF524;
extern s32 D_800AF528;
extern s32 D_800AF538;
extern s32 D_800AF53C;
extern s32 D_800AF540;
extern s32 D_800AF570;
extern s32 D_800AF5A8;
extern s32 D_800AF5AC;
extern s32 D_800AF5B0;
extern s32 D_800AF5B4;
extern s32 D_800AF60C;

void MissionSelect_StartZoom(void) {
    D_800AF570 = 3;
    D_800AF5B4 = 0x28;
    D_800AF5B0 = 0x600;
    D_800AF5AC = 0x600;
    D_800AF520 = 0x3A0;
    D_800AF524 = 0x12E;
    D_800AF528 = 0x20F4;
    D_800AF53C = 0xCA;
    D_800AF540 = 0x1FD6;
    D_800AF518 = 0x4D600;
    D_800AF538 = 0x3A0;
    D_800AF514 = 0;
    D_800AF51C = 0;
    D_800AF60C = 0;
    D_800AF5A8 = 1;
    Snd_Play(0xD5, 0xF);
}
