#include "common.h"

/* identical to Script_Op_PushByte (matched), with its names changed by decomp.wtf */
extern s32 *D_8011D558;

s32 func_8009E95C(u8 **pc, void *self, s32 ret) {
    s32 *sp;

    sp = D_8011D558++;
    *sp = *(*pc)++;
    return ret;
}
