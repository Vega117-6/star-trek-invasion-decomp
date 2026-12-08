#include "common.h"
/** CD_cachefile @ 0x80046800 (SLUS_009.24) [confirmed]
 * strings 'CD_cachefile: dir not found' / 'searching...'
 */

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

typedef struct {
    s32 pos;
    u8 pad[40];
} CdDirEntry;

extern s32 D_8004FF00;
extern s32 D_8004FBF0;
extern CdDirEntry D_8006A13C[];
extern u8 D_8006B760[];
extern u8 D_8006BF60[];
extern CdlFILE D_80069B60[];
extern char D_80018E90[];
extern s16 D_80018ECC[];
extern s16 D_80018ED0[];
extern s8 D_80018ED2;
extern char D_80018EB0[];
extern char D_80018ED4[];
extern char D_80018EF0[];

extern int cd_read(s32 n, s32 pos, u8 *buf);
extern int printf(const char *fmt, ...);
extern CdlLOC *CdIntToPos(s32 i, CdlLOC *p);
extern void *memcpy(void *d, const void *s, u32 n);
extern char *strcpy(char *d, const char *s);

s32 CD_cachefile(s32 dir)
{
    u8 *cp;
    s32 i;
    s32 tmp;

    if (dir == D_8004FF00) {
        return 1;
    }

    if (cd_read(1, D_8006A13C[dir].pos, D_8006B760) != 1) {
        if (D_8004FBF0 > 0) {
            printf(D_80018E90);
        }
        return -1;
    }
    if (D_8004FBF0 > 1) {
        printf(D_80018EB0);
    }
    i = 0;
    cp = D_8006B760;
    while (cp < D_8006B760 + 2048) {
        if (cp[0] == 0) {
            break;
        }
        memcpy(&tmp, &cp[2], 4);
        CdIntToPos(tmp, &D_80069B60[i].pos);
        memcpy(&D_80069B60[i].size, &cp[10], 4);
        switch (i) {
        case 0:
            __builtin_memcpy(D_80069B60[0].name, D_80018ECC, 2);
            break;
        case 1:
            __builtin_memcpy(D_80069B60[1].name, D_80018ED0, 3);
            break;
        default:
            memcpy(D_80069B60[i].name, &cp[33], cp[32]);
            D_80069B60[i].name[cp[32]] = 0;
            break;
        }
        if (D_8004FBF0 > 1) {
            printf(D_80018ED4, D_80069B60[i].pos.minute, D_80069B60[i].pos.second,
                   D_80069B60[i].pos.sector, D_80069B60[i].size, D_80069B60[i].name);
        }
        i++;
        cp += cp[0];
        if (i >= 64) {
            break;
        }
    }
    D_8004FF00 = dir;
    if (i < 64) {
        D_80069B60[i].name[0] = 0;
    }
    if (D_8004FBF0 > 1) {
        printf(D_80018EF0, i);
    }
    return 1;
}
