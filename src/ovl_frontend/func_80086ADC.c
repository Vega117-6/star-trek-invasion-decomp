#include "common.h"
/** MemCard_ScanDirectory @ 0x80086ADC (FRONTEND.OVL) [confirmed]
 * MemCardGetDirentry on channel 0 with filter 0x80074348, sums the blocks used in 0x80094ECC and sets
 * 0x80094EC8=1 if the game's file already exists (bcmp with name 0x800AB318)
 */

typedef struct {
    char name[20];
    s32 attr;
    s32 size;
    s32 pad[3];
} DirEnt;
extern DirEnt D_800AB538[];
extern char D_80074348[];
extern char D_800AB318[];
extern s32 D_800ABF18, D_800ABF34;
extern u32 D_800ABF38;
extern u8 D_80094EC8; extern s32 D_80094ECC;
extern s32 MemCardGetDirentry(s32, char *, DirEnt *, u32 *, s32, s32);
extern s32 MemCardSync(s32, s32 *, s32 *);
extern s32 bcmp(void *, void *, s32);

#define FOUND D_80094EC8
#define TOTAL D_80094ECC

void MemCard_ScanDirectory(void) {
    s16 i;

    FOUND = 0;
    MemCardGetDirentry(0, D_80074348, D_800AB538, &D_800ABF38, 0, 15);
    MemCardSync(0, &D_800ABF18, &D_800ABF34);
    TOTAL = 0;
    for (i = 0; i < D_800ABF38; i++) {
        TOTAL += D_800AB538[i].size;
        if (bcmp(D_800AB318, &D_800AB538[i], 0x16) == 0) {
            FOUND = 1;
        }
    }
}
