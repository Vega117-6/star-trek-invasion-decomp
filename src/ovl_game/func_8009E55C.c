#include "common.h"

/* identical to Script_Op_PushString (matched), with its names changed by decomp.wtf */
extern s32 *D_8011D558;

s32 func_8009E55C(u8 **pc, void *self, s32 ret) {
    s32 *sp;

    sp = D_8011D558++;
    *sp = (s32)(*pc + 1);
    *pc += **pc;
    return ret;
}
