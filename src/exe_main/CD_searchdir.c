#include "common.h"
/** CD_searchdir @ 0x8004675C (SLUS_009.24) [confirmed]
 * Read: scans the directory table (step 0x2C, max 128 entries, base 0x8006A164) for parent and name with strcmp;
 * only caller CdSearchFile.
 */

extern u8 D_8006A164[];
extern u8 D_8006A16C[];
s32 strcmp(char *a, char *b);
s32 CD_searchdir(s32 arg0, char *arg1) {
    s32 i = 0;
    char *name = D_8006A16C;
    s32 off = 0;
    do {
        s32 id = *(s32 *)(D_8006A164 + off);
        if (id == 0) break;
        if (id == arg0) {
            if (strcmp(arg1, name) == 0) return i + 1;
        }
        name += 0x2C;
        i++;
        off += 0x2C;
    } while (i < 0x80);
    return -1;
}
