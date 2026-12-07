/** Briefing_CheckSecretCode1 @ 0x8008D680 (FRONTEND.OVL) [confirmed]
 * Read: copies 20 button masks from 0x80074C88, compares the pressed button (0x80056BA4) with the mask at index
 * 0x800AF628, advances or resets; at end of sequence Movie_Play of the movies 0x800938E0;
 * Cd_CancelAllAndWait/Mem_Alloc.
 */
#include "common.h"

typedef struct MovieEntry {
    s32 sector;
    s32 a;
    s32 b;
    s32 pad;
} MovieEntry;

typedef struct MovieState {
    s32 pad0;
    s32 pad4;
    s32 b;
    s32 sector;
    void *buffer;
    s32 pad14;
    s32 a;
} MovieState;

extern s32 D_80056BA4;
extern s32 D_800AF628[];
extern MovieEntry D_800938E0[1];
extern MovieState D_80093820;

void Cd_CancelAllAndWait(void);
void *Mem_Alloc(s32 size);
s32 Res_GetSector(s32 id);
s32 Movie_Play(MovieState *m);
void Mem_Free(void *p);
void Cd_CallIdleHook(void);
void Gfx_ClearVram(s32 a, s32 b);

s32 Briefing_CheckSecretCode1(void) {
    s32 codes[20] = {0x80, 0x20, 0x10, 0x40, 0x80, 0x20, 0x10, 0x40, 0x80, 0x20, 0x10, 0x40, 0x80, 0x20, 0x10, 0x40, 0x80, 0x20, 0x10, 0x40};
    s32 pressed;
    s32 expected;
    MovieEntry *e;
    MovieEntry *end;

    pressed = D_80056BA4;
    if (pressed != 0) {
        expected = codes[D_800AF628[0]];
        if (pressed & expected) {
            pressed &= ~expected;
            D_800AF628[0]++;
        }
        if (D_800AF628[0] >= 20) {
            D_800AF628[0] = 0;
            Cd_CancelAllAndWait();
            D_80093820.buffer = Mem_Alloc(0x36000);
            for (e = D_800938E0, end = e + 1; e != end; e++) {
                D_80093820.sector = Res_GetSector(e->sector);
                D_80093820.a = e->a;
                D_80093820.b = e->b;
                if (Movie_Play(&D_80093820) == 0) {
                    break;
                }
            }
            Mem_Free(D_80093820.buffer);
            Cd_CallIdleHook();
            Gfx_ClearVram(1, 0);
            D_800AF628[0] = 0;
            return 0;
        }
        if (pressed != 0) {
            D_800AF628[0] = 0;
        }
    }
    return 0;
}
