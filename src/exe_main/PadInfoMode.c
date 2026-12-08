#include "common.h"
/** PadInfoMode @ 0x8004AD8C (SLUS_009.24) [guessed]
 * called with (port,2,0) before configuring the actuators: returns non-zero if the pad has extended mode.
 */

typedef struct {
    u16 *table;         /* 0x00 */
    u8 pad4[0x4C - 4];
    s32 val4C;          /* 0x4C */
    u8 pad50[0xE3 - 0x50];
    u8 count;           /* 0xE3 */
    u8 offs;            /* 0xE4 */
    u8 padE5;
    u16 exId;           /* 0xE6 */
    u8 curId;           /* 0xE8 */
} PadInfoPort;

extern PadInfoPort *(*D_8005639C)(s32 port);

s32 PadInfoMode(s32 port, s32 term, s32 offs)
{
    PadInfoPort *p = D_8005639C(port);

    switch (term) {
    case 1:
        return p->curId;
    case 2:
        return p->exId;
    case 3:
        return p->offs;
    case 4:
        if (offs < 0) {
            return p->count;
        }
        if (offs < p->count) {
            return p->table[offs];
        }
        return 0;
    case 100:
        return p->val4C;
    }
    return 0;
}
