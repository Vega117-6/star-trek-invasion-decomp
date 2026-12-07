#include "common.h"

typedef struct { u8 n; u8 pad[3]; u8 *data; } Sub8;
typedef struct { u8 pad0[8]; Sub8 *subs; u8 pad1[0xEA-0xC]; u8 count; } Obj8;
extern Obj8 *(*D_8005639C)();

u8 func_8004AF58(s32 arg0, s32 arg1, s32 arg2) {
    Obj8 *o = D_8005639C();
    Sub8 *s;
    if (arg1 < 0) return o->count;
    if (arg1 < o->count) {
        s = &o->subs[arg1];
        if (arg2 < 0) return s->n;
        if (arg2 < s->n) return s->data[arg2];
        return 0;
    }
    return 0;
}
