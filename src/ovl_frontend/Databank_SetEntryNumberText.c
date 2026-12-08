#include "common.h"
/** Databank_SetEntryNumberText @ 0x8008FBF0 (FRONTEND.OVL) [confirmed]
 * sprintf('%d\n') of the entry number in 0x800AF698 and sets it as text to reveal (0x800AB2F4)
 */

s32 sprintf(char *buf, const char *fmt, ...);
extern char D_80075D08[];
extern s32 D_800AAB04;
extern char *D_800AB2F4;
extern s32 D_800AB2FC;
extern s32 D_800AF648;
extern char D_800AF698[];
extern s32 D_800AFAC8;
extern s32 D_80093DA4;

void Databank_SetEntryNumberText(void) {
    sprintf(D_800AF698, D_80075D08, D_800AF648 + 1);
    if (D_800AF648 + 1 < 10) {
        D_800AAB04 = 0x10000;
    } else {
        D_800AAB04 = 0x20000;
    }
    D_800AB2F4 = D_800AF698;
    D_80093DA4 = 0x10000;
    D_800AB2FC = 0;
    D_800AFAC8 = 0;
}
