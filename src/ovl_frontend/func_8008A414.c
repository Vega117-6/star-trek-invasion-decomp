#include "common.h"
/** MissionSelect_Init @ 0x8008A414 (FRONTEND.OVL) [confirmed]
 * Called from Frontend_Init: prepares the sphere (StarMap_BuildSphere res 0x13E), Res_Load of models 399, 400,
 * 401, 0x19D and stores in 0x800ABF4C the index of mission 0x8005BCF8-0xD9 (0xD9 if 0)
 */

typedef struct { s16 x, y, w, h; } Rect;
typedef struct {
    Rect clip;
    s16 ofs[2];
    Rect tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u8 drEnv[0x40];
} DrawEnv __attribute__((aligned(4)));

extern s32 D_800569A0, D_8005699C, D_80056998;
extern s32 D_800ABF48, D_800AF534, D_800AF530, D_800AF54C, D_800AF548;
extern s32 D_800AF554, D_800AF550, D_800AF55C, D_800AF558, D_800ABF54, D_800ABF4C;
extern s32 D_8005B538[];
extern s32 D_8005BCF8[];
extern s16 D_80058DCE, D_80058E14;
extern DrawEnv *D_800AAA54, *D_800AAA58;
extern DrawEnv D_800AA960[2];

extern void StarMap_BuildSphere(s32);
extern s32 Res_Load(s32, s32, s32);
extern void SetDrawEnv(void *, void *);

void MissionSelect_Init(void)
{
    D_800569A0 = 0;
    D_8005699C = 0;
    D_80056998 = 0;
    StarMap_BuildSphere(0x13E);
    D_800ABF48 = (s32)D_8005B538;
    D_800AF534 = 0;
    D_800AF530 = Res_Load(0x18F, 0, 0);
    D_800AF54C = 0;
    D_800AF548 = Res_Load(0x190, 0, 0);
    D_800AF554 = 0;
    D_800AF550 = Res_Load(0x191, 0, 0);
    D_800AF55C = 0;
    D_800AF558 = Res_Load(0x19D, 0, 0);
    D_800ABF54 = -10;
    D_80058DCE = 0;
    D_80058E14 = 0;
    if (D_8005BCF8[0] == 0) {
        D_8005BCF8[0] = 0xD9;
    }
    D_800ABF4C = D_8005BCF8[0] - 0xD9;
    D_800AA960[0] = *D_800AAA54;
    D_800AA960[1] = *D_800AAA58;
    D_800AA960[0].clip.x += 0x66;
    D_800AA960[1].clip.x += 0x66;
    D_800AA960[0].clip.w -= 0x66;
    D_800AA960[1].clip.w -= 0x66;
    D_800AA960[0].clip.y += 0x28;
    D_800AA960[1].clip.y += 0x28;
    D_800AA960[0].clip.h -= 0x28;
    D_800AA960[1].clip.h -= 0x28;
    D_800AA960[0].isbg = 0;
    D_800AA960[1].isbg = 0;
    SetDrawEnv(D_800AA960[0].drEnv, &D_800AA960[0]);
    SetDrawEnv(D_800AA960[1].drEnv, &D_800AA960[1]);
}
