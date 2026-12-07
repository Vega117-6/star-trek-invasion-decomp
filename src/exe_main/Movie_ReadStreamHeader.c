/** Movie_ReadStreamHeader @ 0x80042888 (SLUS_009.24) [confirmed]
 * CdDataCallback installed by Movie_DrvCallback (0x800424EC) at the first sector. Copies u16 +4 (frame count)
 * and u8 +6/+7 (width/height) of the 'FMMW' header of the .MMF into the stream descriptor, then
 * CdDataCallback(0). Example: RO_M2_1.MMF = 841 frames, 88x44.
 */
#include "common.h"

extern void *D_80056C6C;
void CdDataCallback(s32 mode, u8 value);

void Movie_ReadStreamHeader(void) {
    u8 *ctx = D_80056C6C;
    u8 *src = *(u8 **)(ctx + 0x14);
    s32 b6;
    s32 b7;

    *(u16 *)(ctx + 4) = *(u16 *)(src + 4);
    b6 = src[6];
    b7 = src[7];
    ctx[6] = b6;
    ctx[7] = b7;
    *(s16 *)(*(u8 **)(ctx + 0x18) + 8) = b6;
    *(s16 *)(*(u8 **)(ctx + 0x1C) + 8) = b6;
    *(s16 *)(*(u8 **)(ctx + 0x18) + 0xA) = b7;
    *(s16 *)(*(u8 **)(ctx + 0x1C) + 0xA) = b7;
    CdDataCallback(0, b7);
}
