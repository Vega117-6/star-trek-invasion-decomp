/** LoadScreen_InitSky @ 0x80034554 (SLUS_009.24) [confirmed]
 * Verified: builds the 33x32 sphere (same formula as Nebula_BuildSphere, 8-byte vertices) at *0x80056B88+0x1530
 * and loads the colours with Res_Load(param_1)+Nebula_LoadColors(file, *0x80056B88+0x90): colours occupy
 * 0x90..0x1110, quad flags 0x1110..0x1510. 0x80056B88 is the loading-screen state (LoadScreen_Stop frees it with
 * Mem_Free); param_1 = 0x8005BD08 or 0x13D by default (GAME LoadScreen_Start 0x80071028). Consumer:
 * LoadScreen_DrawSky -> Sky_DrawStrips. Renamed: not the in-game sky but the loading-screen sky.
 */
#include "common.h"

extern s32 rcos(s32 a);
extern s32 rsin(s32 a);
extern void *Res_Load(s32 id, s32 a, s32 b);
extern void Nebula_LoadColors(void *res, void *out);
extern void Mem_Free(void *p);

u8 *D_80056B88;

void LoadScreen_InitSky(s32 resId) {
    s32 i;
    s32 j;
    s32 angleA;
    s32 angleB;
    s32 offset;
    s32 c1;
    s32 c2;
    s32 s;
    s32 t;
    void *res;

    angleA = -0x400;
    for (i = 0; i < 0x21; i++) {
        angleB = 0;
        for (j = 0; j < 0x20; j++) {
            c1 = rcos(angleA);
            t = rsin(angleB);
            offset = j * 8 + i * 256;
            *(s16 *)(D_80056B88 + offset + 0x1530) = (((c1 * 4095) >> 12) * t) >> 12;
            s = rsin(angleA);
            *(s16 *)(D_80056B88 + offset + 0x1532) = (s * 4095) >> 12;
            c2 = rcos(angleA);
            t = rcos(angleB);
            *(s16 *)(D_80056B88 + offset + 0x1534) = (((c2 * 4095) >> 12) * t) >> 12;
            angleB += 0x80;
        }
        angleA += 0x40;
    }
    res = Res_Load(resId, 0, 0);
    Nebula_LoadColors(res, D_80056B88 + 0x90);
    Mem_Free(res);
}
