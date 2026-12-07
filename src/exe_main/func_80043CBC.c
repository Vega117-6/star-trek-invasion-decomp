#include "common.h"

typedef struct { s32 a; s32 b; } S;
extern S *D_8004FB38;

s32 func_80043CBC(void) {
    S *p = D_8004FB38;
    if (p->b & 1) {
        if (p->a & 1) {
            goto yes;
        }
    }
    return 0;
yes:
    return 1;
}
