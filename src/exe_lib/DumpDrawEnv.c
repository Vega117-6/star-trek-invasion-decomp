#include "common.h"
/** DumpDrawEnv @ 0x80010C8C (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct { short x, y, w, h; } RECT_;
typedef struct { RECT_ clip; short ofs[2]; RECT_ tw; unsigned short tpage; unsigned char dtd, dfe; } DRAWENV_;
extern int (*D_80013F98)();
extern int GetGraphType(void);
extern char D_80010000[], D_80010028[], D_80010040[], D_80010050[], D_80010068[], D_80010074[];
void DumpDrawEnv(DRAWENV_ *env)
{
    D_80013F98(D_80010028, env->clip.x, env->clip.y, env->clip.w, env->clip.h);
    D_80013F98(D_80010040, env->ofs[0], env->ofs[1]);
    D_80013F98(D_80010050, env->tw.x, env->tw.y, env->tw.w, env->tw.h);
    D_80013F98(D_80010068, env->dtd);
    D_80013F98(D_80010074, env->dfe);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        D_80013F98(D_80010000, (env->tpage >> 9) & 3, (env->tpage >> 7) & 3,
                   (env->tpage << 6) & 0x7C0, (env->tpage << 3) & 0x300);
    } else {
        D_80013F98(D_80010000, (env->tpage >> 7) & 3, (env->tpage >> 5) & 3,
                   (env->tpage << 6) & 0x7C0, ((env->tpage << 4) & 0x100) + ((env->tpage >> 2) & 0x200));
    }
}
