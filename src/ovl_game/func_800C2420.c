#include "common.h"

extern s32 *D_8011D8C0;
extern s32 D_8011DA28;

void func_800C2420(s32 unused, s32 arg1) {
    s32 *obj;

    if (arg1 != 0) {
        obj = D_8011D8C0;
        if (obj[2] & 0x4000) {
            D_8011DA28 = 1;
            obj[2] ^= 0x4000;
        }
    }
}
