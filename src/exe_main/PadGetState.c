#include "common.h"
/** PadGetState @ 0x8004ACCC (SLUS_009.24) [guessed]
 * polled in a loop until value 6 (PadStateStable) before PadSetActAlign.
 */

typedef struct PadState { u8 pad0[0x10]; struct PadState *self; u8 pad14[0x1C]; u8 *buf; u32 flags; u8 mode38; u8 pad39[0x10]; u8 state; } PadState;
extern PadState *(*D_8005639C)(void);
s32 PadGetState(void) {
    PadState *p = D_8005639C();
    if ((p->flags & 0xFFFF0000) || (p != p->self && p->mode38 != 0) || *p->buf != 0) {
        switch (p->state) {
        case 3: return 1;
        case 2: return 1;
        case 6: return 4;
        }
    }
    return p->state;
}
