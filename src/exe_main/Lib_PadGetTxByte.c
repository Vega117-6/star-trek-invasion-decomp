#include "common.h"
/** Lib_PadGetTxByte @ 0x8004CFEC (SLUS_009.24) [confirmed]
 * Callback registered at 0x80056390. Chooses the byte to transmit using the counter at +0x45. In polling it
 * reads the enabled actuators from +0x28. In configuration it reads the parameters from +0x2C, padded with 0xFF
 * for command 0x4D and zero for the others.
 */

typedef struct {
    u8 pad0[0x28];
    u8 *bufA;   /* 0x28 */
    u8 *bufB;   /* 0x2C */
    u8 pad30[4];
    u8 lenA;    /* 0x34 */
    u8 lenB;    /* 0x35 */
    u8 type;    /* 0x36 */
    u8 pad37[0x45 - 0x37];
    u8 pos;     /* 0x45 */
    u8 pad46[0x57 - 0x46];
    u8 flags[6]; /* 0x57 */
} PadDirPort;

u8 Lib_PadGetTxByte(PadDirPort *p)
{
    s32 i = p->pos - 3;
    u8 *buf;
    

    switch (p->type) {
    case 0:
        if (i < 6 && p->flags[i] == 0) {
            return 0;
        }
        if (i >= p->lenA) {
            return 0;
        }
        buf = p->bufA;
    read:
        return buf[i];
    case 0x4D:
        if (i >= p->lenB) {
            return 0xFF;
        }
        buf = p->bufB;
        goto read;
    default:
        return (i < p->lenB) ? p->bufB[i] : 0;
    }
}
