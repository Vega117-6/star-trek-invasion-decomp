#include "common.h"
/** Lib_PadNextStep @ 0x8004B840 (SLUS_009.24) [confirmed]
 * Read: picks the step from table 0x8005640C indexed by 0x800563CC, waits for ACK with timer (0x3C), errors
 * 0xFFFFFFFD; called by the vsync handler.
 */

void Lib_PadTimerStart(s32);
s32 Lib_PadWaitAck(void);
extern s32 (*D_80056388)(s32);
extern s32 D_800563CC[];
extern s32 (*D_8005640C[])(s32, s32 *);

void Lib_PadNextStep(s32 arg) {
    s32 result; s32 index; s32 increment; s32 (*next)(s32, s32 *);
    index = D_800563CC[0]; next = D_8005640C[index]; increment = 1; increment += index; D_800563CC[0] = increment; result = next(arg, D_800563CC);
    if (result >= 0) {
        if ((*(s32 *)((u8 *)&D_80056388 + 0x44)) != 0) {
            Lib_PadTimerStart(0x3C);
            if (Lib_PadWaitAck() == 0) {
                D_80056388(-3);
            }
        }
        increment = (*(s32 *)((u8 *)&D_80056388 + 0x44));
        if (increment >= 5) {
            (*(s32 *)((u8 *)&D_80056388 + 0x44)) = increment - 1;
        }
    } else {
        D_80056388(result);
    }
}
