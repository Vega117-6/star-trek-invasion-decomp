/** Fx_SetFlashLight @ 0x80026B5C (SLUS_009.24) [confirmed]
 * if suns are <3 (0x800569A4), activates the flash light: 0x8005B6F8=1, duration 0x8005B6FA=30, position
 * 0x8005B6E8/EC/F0, channel colours 0x8005B6FC/FE/0x8005B700 (param_2 BGR), decay steps 2/2/2 at
 * 0x8005B702/704/706; Obj_RenderAll reads them and sets Light_SetColor(2,...) (light index 2, the same as the
 * third sun: hence the <3 guard); only caller Fx_SpawnExplosionFlash.
 */
#include "common.h"

s32 D_800569A4;
extern s32 D_8005B6E8;
extern s32 D_8005B6EC;
extern s32 D_8005B6F0;
extern s16 D_8005B6F8;
extern s16 D_8005B6FA;
extern s16 D_8005B6FC;
extern s16 D_8005B6FE;
extern s16 D_8005B700;
extern s16 D_8005B702;
extern s16 D_8005B704;
extern s16 D_8005B706;

void Fx_SetFlashLight(void *pos, u32 color) {
    if (D_800569A4 < 3) {
        D_8005B6F8 = 1;
        D_8005B6FA = 0x1E;
        D_8005B6E8 = *(s32 *)((s8 *)pos + 0);
        D_8005B6EC = *(s32 *)((s8 *)pos + 4);
        D_8005B6F0 = *(s32 *)((s8 *)pos + 8);
        D_8005B6FC = color & 0xFF;
        D_8005B6FE = (s16)((s32)(color & 0xFF00) >> 8);
        D_8005B700 = (color >> 16) & 0xFF;
        D_8005B702 = 2;
        D_8005B704 = 2;
        D_8005B706 = 2;
    }
}
