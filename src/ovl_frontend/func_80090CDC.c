#include "common.h"

typedef struct { s32 a[16]; s32 b[16]; s32 c[32]; } Unk90CDC;
extern s32 D_800997B0[16];
extern s32 D_800997F0[16];
extern s32 D_80099834[32];
Unk90CDC *func_80090CDC(Unk90CDC *p) {
    s32 *d;
    s32 *s;
    s32 i;
    d = p->a;
    s = D_800997B0;
    for (i = 15; i != -1; i--) {
        *d++ = *s++;
    }
    d = p->b;
    s = D_800997F0;
    for (i = 15; i != -1; i--) {
        *d++ = *s++;
    }
    d = p->c;
    s = D_80099834;
    for (i = 31; i != -1; i--) {
        *d++ = *s++;
    }
    return p;
}
