#include "common.h"
/** WidgetAnim_Pulse @ 0x80078F70 (FRONTEND.OVL) [confirmed]
 * Tween_ApplyPulse with decrement of desc+0x12; installed by ModelScreen_AnimateIn.
 */

extern s32 Tween_ApplyPulse(void *, void *);
extern void Snd_Play(s32, s32);
void WidgetAnim_Pulse(void *arg0, u8 *arg1, u8 *arg2) {
    s32 *s1;
    u8 *inst;
    void *t;
    inst = arg1;
    t = *(void **)(arg2 + 8 + *(s32 *)((u8 *)arg0 + 0x4C) * 4);
    s1 = *(s32 **)(arg2 + 0x10);
    if (Tween_ApplyPulse(t, s1) == 1) {
        inst[0x12]--;
    } else if ((*(u16 *)(arg2 + 4) & 1) && s1[6] == 0) {
        Snd_Play(0xD5, 0xF);
        *(u16 *)(arg2 + 4) &= 0xFFFE;
    }
}
