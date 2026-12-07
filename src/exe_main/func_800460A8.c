#include "common.h"

extern s32 Lib_CdGetIntr(void);
extern void (*D_8004FBE8)(u8, void *);
extern void (*D_8004FBEC)(u8, void *);
extern u8 *D_8004FEAC;
extern u8 D_8004FEC5[];
extern u8 D_80069B28[];
extern u8 D_80069B30[];

void func_800460A8(void) {
    u8 *channel;
    u8 *previous;
    u8 status;
    s32 intr;

    channel = D_8004FEC5;
    previous = channel - 1;
    status = *D_8004FEAC & 3;
    while ((intr = Lib_CdGetIntr()) != 0) {
        if (intr & 4) {
            if (D_8004FBEC != NULL) {
                D_8004FBEC(channel[0], D_80069B30);
            }
        }
        if (intr & 2) {
            if (D_8004FBE8 != NULL) {
                D_8004FBE8(previous[0], D_80069B28);
            }
        }
    }
    *D_8004FEAC = status;
}
