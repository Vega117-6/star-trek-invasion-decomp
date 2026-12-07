/** Fx_UpdateScreenFlash @ 0x80023358 (SLUS_009.24) [confirmed]
 * if the sum of counters 0x80056998/9C/A0 is non-zero and 0x80058DCE==0 and 0x80058E14==0, calls
 * Gfx_DrawFullscreenTile (semi-transparent TILE 0x62, origin 0,0, size 0x8005C368 x 0x8005C36C, at the head of
 * the OT; the r,g,b parameters do not appear in the decompile, probably the counters); only in viewport 0
 * (0x80058DCC==0) subtracts 5 per frame from each channel (min 0); callers Game_Main (per viewport) and
 * MissionSelect_Update.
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

M2C_UNK Gfx_DrawFullscreenTile(s32, s32, s32);      /* extern */
s32 D_80056998;
s32 D_8005699C;
s32 D_800569A0;
extern s16 D_80058DCC;
extern s16 D_80058DCE;
extern s16 D_80058E14;

void Fx_UpdateScreenFlash(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    if (((D_80056998 + D_8005699C + D_800569A0) != 0) && (D_80058DCE == 0) && (D_80058E14 == 0)) {
        Gfx_DrawFullscreenTile(D_80056998, D_8005699C, D_800569A0);
        if (D_80058DCC == 0) {
            temp_v0 = D_80056998 - 5;
            D_80056998 = temp_v0;
            if (temp_v0 < 0) {
                D_80056998 = 0;
            }
            temp_v0_2 = D_8005699C - 5;
            D_8005699C = temp_v0_2;
            if (temp_v0_2 < 0) {
                D_8005699C = 0;
            }
            temp_v0_3 = D_800569A0 - 5;
            D_800569A0 = temp_v0_3;
            if (temp_v0_3 < 0) {
                D_800569A0 = 0;
            }
        }
    }
}
