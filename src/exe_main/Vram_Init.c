/** Vram_Init @ 0x8003C50C (SLUS_009.24) [confirmed]
 * Pool_Init, Pool_Alloc(2) as sentinel (w=h=0x101, lists at 0), zeroes the per-page counters
 * 0x80069748..0x80069788 and the page mask 0x80056C18. Called from main.
 */
#include "common.h"

typedef struct Vram { s32 first; s32 pad; s32 pad2; s16 a; s16 b; s32 c; s32 d; s32 e; s32 f; } Vram;
void Pool_Init(void);
Vram *Pool_Alloc(s32);
Vram *D_80056C10;
Vram *D_80056C14;
s32 D_80056C18;
s32 D_80056C1C;
s32 D_80056C20;
extern s32 D_80069748[];

void Vram_Init(void) {
    Vram *v;
    s32 *p;

    Pool_Init();
    D_80056C20 = 0;
    v = Pool_Alloc(2);
    D_80056C14 = v;
    D_80056C10 = v;
    D_80056C1C = ((s32 *)D_80056C14)[0];
    v->a = 0x101;
    v->b = 0x101;
    v->e = 0;
    v->f = 0;
    v->c = 0;
    v->d = 0;
    for (p = D_80069748; p < D_80069748 + 16; p++) {
        *p = 0;
    }
    D_80056C18 = 0;
}
