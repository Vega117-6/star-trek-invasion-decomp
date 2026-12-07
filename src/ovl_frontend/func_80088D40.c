/** MemCard_CreateSaveFile @ 0x80088D40 (FRONTEND.OVL) [confirmed]
 * MemCardCreateFile and MemCardOpen of file 0x800AB318, then writes in 0x80-byte blocks (MemCardWriteData)
 * header, icon and data up to 0x40 blocks; returns 1 on success
 */
#include "common.h"

extern char D_800AB318[], D_800AB338[], D_800AB3B8[], D_800AB438[], D_800AB4B8[], D_800AB818[], D_800AB898[];
extern s32 D_800ABF18, D_800ABF34;
extern s16 D_800ABF30;
extern s16 D_8011A100;
extern s16 MemCardCreateFile(s32, char *, s32);
extern s16 MemCardOpen(s32, char *, s32);
extern void MemCardClose(void);
extern s32 MemCardSync(s32, s32 *, s32 *);
extern s16 MemCardWriteData(char *, s32, s32);

s32 MemCard_CreateSaveFile(void) {
    s32 *cmd = &D_800ABF18;
    s32 *res = &D_800ABF34;

    D_800ABF30 = MemCardCreateFile(0, D_800AB318, 1);
    MemCardSync(0, cmd, res);
    D_800ABF30 = MemCardOpen(0, D_800AB318, 2);
    if (D_800ABF30 != 0) {
fail:
        MemCardClose();
        return 0;
    }
    MemCardSync(0, cmd, res);
    D_8011A100 = 0;
    do {
        if (D_8011A100 == 0) D_800ABF30 = MemCardWriteData(D_800AB338, 0, 0x80);
        if (D_8011A100 == 1) D_800ABF30 = MemCardWriteData(D_800AB3B8, 0x80, 0x80);
        if (D_8011A100 == 2) D_800ABF30 = MemCardWriteData(D_800AB438, 0x100, 0x80);
        if (D_8011A100 == 3) D_800ABF30 = MemCardWriteData(D_800AB4B8, 0x180, 0x80);
        if (D_8011A100 == 4) D_800ABF30 = MemCardWriteData(D_800AB898, 0x200, 0x80);
        if (D_8011A100 >= 5) D_800ABF30 = MemCardWriteData(D_800AB818, D_8011A100 << 7, 0x80);
        if (D_800ABF30 == 0) goto fail;
        MemCardSync(0, &D_800ABF18, &D_800ABF34);
        if (D_800ABF34 != 0) goto fail;
        D_8011A100++;
    } while (D_8011A100 < 64);
    MemCardClose();
    return 1;
}
