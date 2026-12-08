#include "common.h"
/** Lib_StDmaCallback @ 0x80047460 (SLUS_009.24) [confirmed]
 * Read: closes the ring slot (state 2), copies the header to 0x8006BF60/64, advances the index and calls the
 * user callback 0x8006BF70; called by Lib_StReadyCallback.
 */

typedef struct { u8 minute, second, sector, track; } CdlLOC;
typedef struct {
    u16 status;
    u16 pad2;
    s32 pad4;
    s32 frame;      /* 0x08 */
    s32 pad0C[4];
    CdlLOC loc;     /* 0x1C */
} StRing;
typedef struct { CdlLOC loc; } StInfo; extern volatile s32 D_8006BF64;

extern s32 D_80069AFC;
extern s32 D_80069B04;
extern volatile s32 D_80069B08;
extern StRing *D_80069B20;
extern StInfo D_8006BF60;
extern void (*D_8006BF70)();

void Lib_StDmaCallback(void) {
    StRing *r;

    r = &D_80069B20[D_80069B08];
    r->status = 2;
    D_8006BF60.loc = r->loc;
    D_8006BF64 = r->frame;
    D_80069B08 = D_80069B04;
    if (D_8006BF70 != 0) {
        D_8006BF70();
    }
    D_80069AFC = 0;
}
