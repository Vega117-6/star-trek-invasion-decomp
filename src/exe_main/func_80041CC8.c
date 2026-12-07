#include "common.h"

void func_8004143C(void);
void func_80041A98(void);
extern void *D_80056C4C;
extern void *D_80056C58;
extern void *D_800699D0[4];
void func_80041CC8(void) {
    s32 i;
    D_80056C4C = func_8004143C;
    D_80056C58 = func_80041A98;
    for (i = 0; i != 4; i++) {
        D_800699D0[i] = NULL;
    }
}
