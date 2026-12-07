/** Briefing_CheckSecretCode2 @ 0x8008D818 (FRONTEND.OVL) [confirmed]
 * Read: copies 25 masks from 0x80074CD8 and compares with 0x800AF62C like Briefing_CheckSecretCode1; at end of
 * sequence Movie_Play of the movies 0x800938F0.
 */
#include "common.h"

typedef struct Table {
    u32 w[25];
} Table;

typedef struct MovieEntry {
    s32 id;
    s32 a;
    s32 b;
    s32 pad;
} MovieEntry;

extern Table D_80074CD8;
extern MovieEntry D_800938F0[];
extern s32 D_80093830[];
extern u32 D_80056BA4;
extern s32 D_800AF62C[];

void Cd_CancelAllAndWait(void);
s32 Mem_Alloc(s32);
void Mem_Free(s32);
s32 Res_GetSector(s32);
s32 Movie_Play(s32 *);
void Cd_CallIdleHook(void);
void Gfx_ClearVram(s32, s32);

s32 Briefing_CheckSecretCode2(void) {
    Table table = D_80074CD8;
    u32 pressed;
    u32 key;
    s32 buf;
    s32 *mp;
    s32 ok;
    MovieEntry *e;
    MovieEntry *end;

    pressed = D_80056BA4;
    if (pressed == 0) {
        return 0;
    }
    key = table.w[D_800AF62C[0]];
    if (pressed & key) {
        pressed &= ~key;
        D_800AF62C[0]++;
    }
    ok = D_800AF62C[0] < 25;
    if (!ok) {
        D_800AF62C[0] = 0;
        Cd_CancelAllAndWait();
        buf = Mem_Alloc(0x36000);
        D_80093830[0] = buf;
        e = D_800938F0;
        end = e + 1;
        if (e != end) {
        mp = D_80093830 - 1;
        do {
            mp[0] = Res_GetSector(e->id);
            mp[3] = e->a;
            mp[-1] = e->b;
            if (Movie_Play(mp - 3) == 0) {
                break;
            }
            e++;
        } while (e != end);
        }
        Mem_Free(D_80093830[0]);
        Cd_CallIdleHook();
        Gfx_ClearVram(1, 0);
        D_800AF62C[0] = 0;
        return 0;
    }
    if (pressed != 0) {
        D_800AF62C[0] = 0;
    }
    return 0;
}
