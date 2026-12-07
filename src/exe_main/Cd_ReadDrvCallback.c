/** Cd_ReadDrvCallback @ 0x80040A34 (SLUS_009.24) [confirmed]
 * Pointer to +0x10 of the READ driver struct 0x8004FA88 (read from the executable): at command end calls the
 * request's sector handler (+0x10)->+0xC; on error SetMode/0x1B and Cd_SetResult; on resume Cd_ReadDrvStart.
 */
#include "common.h"

/* CD reader callback: handles read events and drive control events */
typedef struct CdDriveOps {
    u8 unused[0xC];
    s32 (*stop)(void);
} CdDriveOps;

typedef struct CdDrive {
    u8 unused0[0x9];
    u8 mode;
    u8 flag;
    u8 unused1[5];
    CdDriveOps *ops;
} CdDrive;

s32 CdControl(s32, s32, u8 *);
s32 CdControlB(s32, s32 *, s32);
s32 Cd_ReadDrvStart(CdDrive *drive);
s32 Cd_SetResult(CdDrive *drive, u8 result);
extern s32 D_8004FA89;
extern volatile s32 D_80056C5C;
extern volatile s32 D_80056C74;

s32 Cd_ReadDrvCallback(CdDrive *drive, s32 event, s32 unusedArg, s32 arg3) {
    u8 result;

    if (event == 1) {
        if (arg3 == 2) {
            drive->flag = 0;
            D_80056C5C = 0;
            return drive->ops->stop();
        }
    }
    if (event == 2) {
        if (arg3 == 1) {
            D_80056C74 = 0;
            CdControlB(0xE, &D_8004FA89, 0);
            D_80056C74 = event;
            if (CdControl(0x1B, 0, &result) == 0) {
                Cd_SetResult(drive, result);
            }
            return 0;
        }
        if (arg3 == 3) {
            if ((drive->mode & 7) == 4) {
                D_80056C74 = 0;
                return 0;
            }
            Cd_ReadDrvStart(drive);
        }
    }
    return 0;
}
