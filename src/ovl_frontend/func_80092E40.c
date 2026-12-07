/** MemCardUnformat @ 0x80092E40 (FRONTEND.OVL) [guessed]
 * libmcrd (chan): writes 128 bytes of 0xFF to sectors 0..14 with _new_card/_card_write and HW event wait; string
 * Access Denied. : system busy. Twin of MemCardFormat (0x80092DB4).
 */
#include "common.h"

void Lib_McrdClearEvents(void);
s32 Lib_McrdWaitHwEvent(void);
void _card_write(s32, s32, s8 *);
void _new_card(void);
s32 printf(const char *, ...);
extern char D_80075EC4[];
typedef struct { s32 busy; s32 r[4]; } McS; extern McS D_800AFBC8;
s32 MemCardUnformat(s32 chan) {
    s8 buf[128];
    s32 i;
    s8 ff;
    McS *p = (McS *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    if (*(volatile s32 *)&p->busy != 0) {
        printf(D_80075EC4);
        return -1;
    }
    ff = -1;
    for (i = 127; i >= 0; i--) {
        buf[i] = ff;
    }
    for (i = 0; i < 15; i++) {
        Lib_McrdClearEvents();
        _new_card();
        _card_write(chan, i, buf);
        if (Lib_McrdWaitHwEvent() != 0) {
            return 0;
        }
    }
    return 1;
}
void CD_cw(void) {}
