/** Lib_CdResetMode @ 0x800442CC (SLUS_009.24) [confirmed]
 * Read: mode 2 -> CD_initintr; otherwise CD_init, and with mode 1 also CD_initvol; semantics of libcd's
 * CdReset(mode); not renamed because 0x800441C0 already calls CdReset.
 */
#include "common.h"

int CD_init(void);
int CD_initintr(void);
int CD_initvol(void);

/* the 0 return is an opaque zero (r >> 31 >> 1) computed before the test: jump.c moves it before the branch
   ("x = b; if (...) x = a") but store-flag does not fire because it is not a constant; combine folds it to 0 afterwards */
int Lib_CdResetMode(int mode) {
    int r;
    int zero;

    if (mode == 2) {
        CD_initintr();
        return 1;
    }

    if (CD_init()) {
        return 0;
    }

    if (mode == 1) {
        r = CD_initvol();
        zero = (u32)r >> 31 >> 1;
        if (r == 0) {
            return 1;
        }
        return zero;
    }

    return 1;
}
