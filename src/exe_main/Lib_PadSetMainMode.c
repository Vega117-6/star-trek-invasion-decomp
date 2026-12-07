/** Lib_PadSetMainMode @ 0x8004C530 (SLUS_009.24) [confirmed]
 * Read: sets +0x46, callbacks +0x14/+0x18 (Lib_PadModeCallback), +0x51/+0x52/+0x53; only caller PadSetMainMode.
 */
#include "common.h"

typedef struct {
    u8 pad0[0x14];
    void *cb14;
    void *cb18;
    u8 pad1c[0x46 - 0x1C];
    u8 b46;
    u8 pad47[0x51 - 0x47];
    u8 mode;
    u8 lock;
    u8 same;
    u8 pad54[0xE4 - 0x54];
    u8 curMode;
} PadPort;
extern s32 (*D_800563A4)();
extern void Lib_PadModeCallback();
extern void func_8004C5C8();
s32 Lib_PadSetMainMode(PadPort *p, s32 mode, s32 lock) {
    u8 m = (mode << 24) >> 24;
    if (D_800563A4(p) != 0) return 0;
    p->b46 = 1;
    p->cb14 = func_8004C5C8;
    p->cb18 = Lib_PadModeCallback;
    p->mode = mode;
    p->lock = lock;
    p->same = m == p->curMode;
    return 1;
}
