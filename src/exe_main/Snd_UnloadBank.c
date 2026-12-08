#include "common.h"
/** Snd_UnloadBank @ 0x8003F224 (SLUS_009.24) [confirmed]
 * Read: waits for Snd_PollBankLoad and frees the bank 0x8006998C.
 */

s32 Snd_PollBankLoad(void);
void Mem_Free(void *p);
extern void *D_8006998C[];
void Snd_UnloadBank(void) {
    while (Snd_PollBankLoad() == 0) {
    }
    if (D_8006998C[0] != NULL) {
        Mem_Free(D_8006998C[0]);
    }
    D_8006998C[0] = NULL;
}
