#include "common.h"

extern char *D_8004FC8C[];
extern char D_80018AB4[];
char *func_800443A0(u8 i) {
    char *r;
    if (i < 7) {
        r = D_8004FC8C[i];
    } else {
        r = D_80018AB4;
    }
    return r;
}
