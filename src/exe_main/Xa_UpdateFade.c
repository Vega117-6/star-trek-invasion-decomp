/** Xa_UpdateFade @ 0x80041678 (SLUS_009.24) [confirmed]
 * Read: moves the current level (+6) towards the target (+5) in steps of +7 and applies it with Xa_SetCdMix;
 * calls callback +0xC at the end. Called from Xa_DrvFinish.
 */
#include "common.h"

typedef s32 (*XaFadeCallback)(void *);
typedef struct XaFade { u8 pad0[5]; u8 target; u8 current; u8 step; u8 pad8[4]; XaFadeCallback callback; } XaFade;
extern void Xa_SetCdMix(s32 mix);
void Xa_UpdateFade(void *arg0) {
    XaFade *fade = *(XaFade **)((u8 *)arg0 + 0x10);
    u32 cur = fade->current;
    u32 target = fade->target;
    u32 step;
    if (cur == target) {
        if (cur == 0 && fade->callback != 0) {
            if (fade->callback(arg0) == 1) fade->callback = 0;
        }
        return;
    }
    step = fade->step;
    if (cur < target) {
        cur += step;
        if (target < cur) cur = target;
    } else {
        if (cur < step) cur = target;
        else {
            cur -= step;
            if (cur < target) cur = target;
        }
    }
    fade->current = cur;
    Xa_SetCdMix(cur & 0xFF);
    if (cur == 0 && fade->callback != 0) {
        if (fade->callback(arg0) == 1) fade->callback = 0;
    }
}
