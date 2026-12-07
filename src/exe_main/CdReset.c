/** CdReset @ 0x800441C0 (SLUS_009.24) [guessed]
 * CD_init()==0 && CD_initvol()==0, called only by CdInit
 */
#include "common.h"

s32 CD_init(void);
s32 CD_initvol(void);
s32 CdReset(s32 mode) {
    if (CD_init() != 0) {
        return 0;
    }
    return CD_initvol() == 0;
}
