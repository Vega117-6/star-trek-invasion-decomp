/** Lib_PadQueryResult @ 0x8004BE70 (SLUS_009.24) [confirmed]
 * Read: for steps 3 and 4 reads the response (bytes 4,5 -> +0xE6, count -> +0xEC) and computes the buffer;
 * called by Lib_PadParseResponse.
 */
#include "common.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *rxBuf;          /* 0x3C */
    u8 pad40[6];
    u8 state;           /* 0x46 */
    u8 index;           /* 0x47 */
    u8 pad48;
    u8 error;           /* 0x49 */
    u8 pad4A[0x63 - 0x4A];
    u8 tables[0xE3 - 0x63]; /* 0x63 */
    u8 id;              /* 0xE3 */
    u8 mode;            /* 0xE4 */
    u8 padE5;
    s16 size;           /* 0xE6 */
    u8 padE8;
    u8 actCount;        /* 0xE9 */
    u8 total;           /* 0xEA */
    u8 padEB;
    s32 offset;         /* 0xEC */
} PadPort;

extern s32 Lib_PadCalcBufSize(PadPort *p);
extern s32 Lib_PadSetupTables(PadPort *p, u8 *tables);

s32 Lib_PadQueryResult(PadPort *p)
{
    switch (p->state) {
    case 2:
        p->id = p->rxBuf[3];
        p->mode = p->rxBuf[4];
        p->size = 0;
        p->actCount = p->rxBuf[5];
        p->total = p->rxBuf[6];
        p->offset = 0;
        break;
    case 3:
        p->size = (p->rxBuf[4] << 8) + p->rxBuf[5];
        p->index = 0;
        break;
    case 4:
        p->offset += 8 + ((p->rxBuf[4] + 3) & 0x1FC);
        if (++p->index < p->total) {
            return 0;
        }
        if (Lib_PadCalcBufSize(p) > 0x80) {
            p->state = 0xFE;
            p->error = 2;
        } else {
            p->state = 0xFF;
            Lib_PadSetupTables(p, p->tables);
            p->state = 2;
        }
        return 0;
    }
    return 1;
}
