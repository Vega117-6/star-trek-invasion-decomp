/** CdSearchFile @ 0x800461A0 (SLUS_009.24) [confirmed]
 * libcd string '%s: path level (%d) error'; called by Res_Init with the name STARTREK.RES
 */
#include "common.h"

typedef struct { u8 minute, second, sector, track; } CdlLOC_;
typedef struct { CdlLOC_ pos; u32 size; s8 name[16]; } CdlFILE_;
extern CdlFILE_ D_80069B60[];
extern char D_80018D24[], D_80018D40[], D_80018D58[], D_80018D74[], D_80018D94[], D_80018DA0[];
extern s32 D_8004FBF0;
extern s32 D_8004FBFC;
extern s32 D_8004FF04;
int printf(const char *, ...);
s32 CD_newmedia(void);
s32 CD_searchdir(s32, s8 *);
s32 CD_cachefile(s32);
s32 Lib_CdCompareName(s8 *, s8 *);

CdlFILE_ *CdSearchFile(CdlFILE_ *fp, s8 *name)
{
    s8 tmp[16];
    s8 *p, *q;
    s32 i, dir;
    s32 sep, err, c;

    if (D_8004FF04 != D_8004FBFC) {
        if (!CD_newmedia()) {
            return 0;
        }
        D_8004FF04 = D_8004FBFC;
    }
    if (*name != 0x5C) {
        return 0;
    }
    *(volatile s8 *)tmp = 0;
    dir = 1;
    p = name;
    i = 0;
    sep = 0x5C;
    err = -1;
    for (; i < 8; i++) {
        q = tmp;
        c = sep;
        while (*p != c) {
            c = 0x5C;
            if (*p == 0) {
                break;
            }
            *q++ = *p++;
        }
        if (*p == 0) {
            break;
        }
        p++;
        *q = 0;
        if ((dir = CD_searchdir(dir, tmp)) == err) {
            tmp[0] = 0;
            break;
        }
    }
    if (i >= 8) {
        if (D_8004FBF0 > 0) {
            printf(D_80018D24, name, i);
        }
        return 0;
    }
    if (tmp[0] == 0) {
        if (D_8004FBF0 > 0) {
            printf(D_80018D40, name);
        }
        return 0;
    }
    *q = 0;
    if (!CD_cachefile(dir)) {
        if (D_8004FBF0 > 0) {
            printf(D_80018D58);
        }
        return 0;
    }
    if (D_8004FBF0 > 1) {
        printf(D_80018D74, tmp);
    }
    for (i = 0; i < 64; i++) {
        if (D_80069B60[i].name[0] == 0) {
            break;
        }
        if (Lib_CdCompareName(D_80069B60[i].name, tmp)) {
            if (D_8004FBF0 > 1) {
                printf(D_80018D94, tmp);
            }
            *fp = D_80069B60[i];
            return &D_80069B60[i];
        }
    }
    if (D_8004FBF0 > 0) {
        printf(D_80018DA0, tmp);
    }
    return 0;
}
