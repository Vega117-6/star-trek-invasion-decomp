#include "common.h"

typedef struct { u8 v[5]; } Rec5;
typedef struct { u8 pad0[4]; Rec5 *recs; u8 pad1[0xE9-8]; u8 count; } Obj5;
extern Obj5 *(*D_8005639C)();

u8 func_8004AE84(s32 arg0, s32 arg1, s32 arg2) {
    Obj5 *o = D_8005639C();
    Rec5 *r;
    if (arg1 < 0) return o->count;
    if (arg1 < o->count) {
        r = o->recs; r += arg1;
        switch (arg2) {
        case 1: return r->v[0];
        case 2: return r->v[1];
        case 3: return r->v[2];
        case 4: return r->v[3];
        case 5: return r->v[4];
        }
    }
    return 0;
}
