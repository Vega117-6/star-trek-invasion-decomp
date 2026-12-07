/** CD_initvol @ 0x80045A2C (SLUS_009.24) [confirmed]
 * sets the SPU volumes (+0x180/+0x1B0) and the CD attenuation to 0x80
 */
#include "common.h"

extern void *D_8004FEC0;
extern u8 *D_8004FEAC;
extern u8 *D_8004FEB0;
extern u8 *D_8004FEB4;
extern u8 *D_8004FEB8;

s32 CD_initvol(void) {
    u8 vol[4];

    if (*(u16 *)((u8 *)D_8004FEC0 + 0x1B8) == 0) {
        if (*(u16 *)((u8 *)D_8004FEC0 + 0x1BA) == 0) {
            *(s16 *)((u8 *)D_8004FEC0 + 0x180) = 0x3FFF;
            *(s16 *)((u8 *)D_8004FEC0 + 0x182) = 0x3FFF;
        }
    }
    *(s16 *)((u8 *)D_8004FEC0 + 0x1B0) = 0x3FFF;
    *(s16 *)((u8 *)D_8004FEC0 + 0x1B2) = 0x3FFF;
    *(u16 *)((u8 *)D_8004FEC0 + 0x1AA) = 0xC001;
    vol[2] = 0x80;
    vol[0] = 0x80;
    vol[3] = 0;
    vol[1] = 0;
    *D_8004FEAC = 2;
    *D_8004FEB4 = vol[0];
    *D_8004FEB8 = vol[1];
    *D_8004FEAC = 3;
    *D_8004FEB0 = vol[2];
    *D_8004FEB4 = vol[3];
    *D_8004FEB8 = 0x20;
    return 0;
}
