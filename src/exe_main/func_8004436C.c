#include "common.h"

extern char *D_8004FC0C[];
extern char D_80018AB4[];
char *func_8004436C(u8 i) {
    char *r;
    if (i < 28) {
        r = D_8004FC0C[i];
    } else {
        r = D_80018AB4;
    }
    return r;
}
