#include "common.h"
/** Lib_CdCompareName @ 0x80046478 (SLUS_009.24) [confirmed]
 * Read: strncmp(a,b,12)==0; only caller CdSearchFile (12-character name comparison).
 */

s32 strncmp(char *, char *, s32);
s32 Lib_CdCompareName(char *a, char *b) {
    return strncmp(a, b, 12) == 0;
}
