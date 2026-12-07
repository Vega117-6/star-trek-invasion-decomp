/** CD_newmedia @ 0x80046498 (SLUS_009.24) [confirmed]
 * strings 'CD_newmedia: ...', reads the PVD 'CD001' and the path table
 */
#include "common.h"

typedef union {
    s32 addr;
    struct {
        u8 unk0;
        u8 unk1;
        u8 unk2;
        u8 unk3;
    } i;
} LBA;

typedef struct {
    s32 id;
    s32 parent;
    LBA loc;
    char name[32];
} CdlDIR;

extern CdlDIR D_8006A160[];
extern u8 D_8006B760[];
extern char D_80018DB0[], D_80018DDC[], D_80018DE4[], D_80018E14[], D_80018E38[], D_80018E58[], D_80018E6C[];
extern s32 D_8004FBF0;
extern s32 D_8004FF00;
int printf(const char *, ...);
s32 cd_read(s32, s32, u8 *);
s32 strncmp(const char *, const char *, s32);
void *memcpy(void *, const void *, s32);

s32 CD_newmedia(void)
{
    LBA pathTableLBA;
    u8 *pathTablePtr;
    s32 i;
    u8 *buf;

    /* opaque address: keeps load_buf in $s0 like the original libcd */
    buf = (u8 *)((u32)D_8006B760 >> 31 >> 1 | (u32)D_8006B760);

    if (cd_read(1, 0x10, buf) != 1) {
        if (D_8004FBF0 > 0) {
            printf(D_80018DB0);
        }
        return 0;
    }
    if (strncmp(&buf[1], D_80018DDC, 5) != 0) {
        if (D_8004FBF0 > 0) {
            printf(D_80018DE4);
        }
        return 0;
    }
    (&pathTableLBA)->i = ((LBA *)(&buf[0x8C]))->i;
    if (cd_read(1, pathTableLBA.addr, buf) != 1) {
        if (D_8004FBF0 > 0) {
            printf(D_80018E14, pathTableLBA.addr);
        }
        return 0;
    }
    if (D_8004FBF0 > 1) {
        printf(D_80018E38);
    }
    i = 0;
    pathTablePtr = buf;
    while (pathTablePtr < (u8 *)((u32)buf >> 31 >> 1 | (u32)buf) + 0x800) {
        if (pathTablePtr[0] == 0) {
            break;
        }
        D_8006A160[i].loc.i = ((LBA *)(&pathTablePtr[2]))->i;
        D_8006A160[i].parent = pathTablePtr[6];
        D_8006A160[i].id = i + 1;
        memcpy(D_8006A160[i].name, &pathTablePtr[8], pathTablePtr[0]);
        D_8006A160[i].name[pathTablePtr[0]] = '\0';
        pathTablePtr += 8 + pathTablePtr[0] + pathTablePtr[0] % 2;
        if (D_8004FBF0 > 1) {
            printf(D_80018E58, D_8006A160[i].loc.addr, D_8006A160[i].id, D_8006A160[i].parent, D_8006A160[i].name);
        }
        if (++i >= 128) {
            break;
        }
    }
    if (i < 128) {
        D_8006A160[i].parent = 0;
    }
    D_8004FF00 = 0;
    if (D_8004FBF0 > 1) {
        printf(D_80018E6C, i);
    }
    return 1;
}
