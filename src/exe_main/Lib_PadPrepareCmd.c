#include "common.h"
/** Lib_PadPrepareCmd @ 0x8004D3C4 (SLUS_009.24) [confirmed]
 * Read: depending on +0x46 chooses the command (Lib_PadCmd43 to enter/exit configuration, otherwise
 * Lib_PadQueryStep); function pointer in 0x800563A0.
 */

typedef struct PadPort {
    u8 pad0[0x14];
    void (*handler)(struct PadPort *); /* 0x14 */
    u8 pad18[0x3C - 0x18];
    u8 *rxBuf;              /* 0x3C */
    u8 pad40[0x46 - 0x40];
    u8 state;               /* 0x46 */
    u8 pad47[2];
    u8 error;               /* 0x49 */
    u8 pad4A[0xE8 - 0x4A];
    u8 curId;               /* 0xE8 */
} PadPort;

extern void (*D_8005638C)(PadPort *p);
void Lib_PadCmd43(PadPort *p, s32 on);
void Lib_PadQueryStep(PadPort *p);

s32 Lib_PadPrepareCmd(PadPort *p) {
    if (p->rxBuf[0] == 0xF3) {
        if (p->curId == 0) {
            Lib_PadCmd43(p, 0);
            return 0;
        }
        if (p->error == 2) {
            D_8005638C(p);
        }
    }
    switch (p->state) {
    case 1:
        Lib_PadCmd43(p, 1);
        break;
    case 0xFE:
        Lib_PadCmd43(p, 0);
        break;
    case 0:
    case 0xFF:
        break;
    default:
        if (p->handler != NULL) {
            p->handler(p);
        } else {
            Lib_PadQueryStep(p);
        }
        break;
    }
    return 0;
}
