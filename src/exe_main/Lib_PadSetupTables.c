/** Lib_PadSetupTables @ 0x8004BFF4 (SLUS_009.24) [confirmed]
 * Read: checks that the buffer is not already assigned, sets pointers +0, +4, +8 and callback
 * Lib_PadIssueActCmd; called by Lib_PadQueryResult.
 */
#include "common.h"

extern s32 (*D_800563A4)(void);
extern void Lib_PadIssueActCmd();
extern void func_8004C170();

typedef struct {
    s32 off0;
    s32 off4;
    s32 off8;
    s32 pad0C;
    s32 pad10;
    void (*cb14)();
    void (*cb18)();
    u8 pad1C[0x46 - 0x1C];
    u8 b46;
    u8 b47;
    u8 b48;
    u8 b49;
    u8 pad4A[0xE3 - 0x4A];
    u8 bE3;
    u8 padE4[5];
    u8 bE9;
} PadTab;
s32 Lib_PadSetupTables(PadTab *p, s32 size) {
    s32 n;

    if (size != 0) {
        if (p->off4 != 0) {
            return 0;
        }
        if (D_800563A4() == 0) {
            goto setup;
        }
    }
    return 0;
setup:
    n = (size + 3) >> 2;
    p->b49 = 4;
    p->off0 = n << 2;
    p->b46 = 1;
    p->cb14 = Lib_PadIssueActCmd;
    p->cb18 = func_8004C170;
    p->b47 = 0;
    p->off4 = (n << 2) + ((p->bE3 + 1) >> 1) * 4;
    p->off8 = p->off4 + ((p->bE9 * 5 + 3) & 0xFFC);
    return 1;
}
