#include "common.h"
/** _SpuInit @ 0x8004E440 (SLUS_009.24) [confirmed]
 * ResetCallback, _spu_init, clears 24 entries, SpuStart; called by the SpuInit wrapper (today named
 * 'SsUtReverbOff')
 */

typedef struct {
    s32 mode;
    s16 left;
    s16 right;
    s32 delay;
    s32 feedback;
} RevAttr;
extern void ResetCallback(void);
extern void SpuStart(void);
extern void _spu_FsetRXX(s32, s32, s32);
extern void _spu_init(s32);
extern s32 D_8005644C;
extern s32 D_8005649C;
extern s32 D_800564A0;
extern s32 D_800564A4;
extern s32 D_800564A8;
extern s32 D_800564AC;
extern RevAttr D_800564B4;
extern s32 D_800564C4;
extern s32 D_800564C8;
extern u16 D_800564FA;
extern s32 D_800564FC;
extern s32 D_80056510;
extern s32 D_80056514;
extern s32 D_80056518;
extern s32 D_80056920[];

void _SpuInit(s32 mode) {
    s32 i;
    u16 *p;
    s32 fill;
    RevAttr *r;

    ResetCallback();
    _spu_init(mode);
    fill = 0xC000;
    if (mode == 0) {
        i = 23;
        p = &D_800564FA;
        do {
            *p = fill;
            i--;
            p--;
        } while (i >= 0);
    }
    SpuStart();
    r = (RevAttr *)((u32)&D_800564B4 >> 31 >> 1 | (u32)&D_800564B4);
    { s32 x = D_80056920[0];
    D_800564A4 = 0;
    D_800564A8 = 0;
    r->mode = 0;
    r->left = 0;
    r->right = 0;
    r->delay = 0;
    r->feedback = 0;
    D_800564AC = x;
    _spu_FsetRXX(0xD1, x, 0); }
    D_80056510 = 0;
    D_80056514 = 0;
    D_80056518 = 0;
    D_800564A0 = 0;
    D_8005644C = 0;
    D_8005649C = 0;
    D_800564C8 = 0;
    D_800564C4 = 0;
    D_800564FC = 0;
}
