#include "common.h"
/** Pad_UpdateVibration @ 0x80038168 (SLUS_009.24) [confirmed]
 * Read: decrements the duration timers, zeroes the intensity when a timer expires, and sends with
 * PadSetAct/PadSetActAlign when PadGetState allows it.
 */

typedef struct { u8 b[2]; } P2;
s32 PadGetState(s32 port);
s32 PadSetAct(s32 port, void *data, s32 len);
s32 PadSetActAlign(s32 port, void *data);

s32 D_80056A74;
u8 D_80056A7A;
P2 D_80056B94[2];
P2 D_80056B98[2];

void Pad_UpdateVibration(s32 port) {
    u8 *act;
    u8 *timer;
    u8 *end;
    s32 one;
    s32 two;
    s32 state;
    s32 base;
    u8 tmp;
    s32 i;

    one = 1;
    for (i = 0; i < 2; i++) {
        tmp = D_80056B98[port].b[i];
        if (tmp != 0) {
            D_80056B98[port].b[i] = tmp - 1;
        } else if (D_80056B94[port].b[i] != 0) {
            D_80056B94[port].b[i] = 0;
            D_80056A7A = one;
        }
    }

    base = port * 0x10;
    state = PadGetState(base);
    two = 2;
    if (state == 1) {
        D_80056A7A = 1;
    }
    if (D_80056A7A != 0) {
        PadSetAct(base, &D_80056B94[port], 2);
        if (state == two) {
            D_80056A7A = 0;
        } else if (state == 6 && PadSetActAlign(base, &D_80056A74) != 0) {
            D_80056A7A = 0;
        }
    }
}
