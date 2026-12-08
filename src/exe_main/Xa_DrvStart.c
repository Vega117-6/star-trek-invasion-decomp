#include "common.h"
/** Xa_DrvStart @ 0x80041AA0 (SLUS_009.24) [confirmed]
 * Read: if the request is not cancelled (flag 8) calls Xa_StartCommand(req, 0x15 = CdlSeekL); start of the
 * 'ADPCM' driver.
 */

typedef struct { u8 pad[9]; u8 flags; } Xa;
void Xa_StartCommand(Xa *, s32);
s32 Xa_DrvStart(Xa *xa) {
    if (xa->flags & 8) {
        return 0;
    }
    Xa_StartCommand(xa, 0x15);
    return 1;
}
