#include "common.h"
/** Cd_Resume @ 0x8003FE7C (SLUS_009.24) [confirmed]
 * Read: if the head request (0x80056C48) is not in state 1, resets it to 0 and calls Cd_StartNext. Called from
 * the pause menu and after the memory card.
 */

typedef struct CdReq {
    u8 pad0[9];
    volatile u8 f9;
} CdReq;
CdReq *D_80056C48;
void Cd_StartNext(void);
void Cd_Resume(void) {
    if (D_80056C48 != NULL && (D_80056C48->f9 & 7) != 1) {
        D_80056C48->f9 = 0;
        Cd_StartNext();
        while (D_80056C48 != NULL && (D_80056C48->f9 & 7) == 0);
    }
}
