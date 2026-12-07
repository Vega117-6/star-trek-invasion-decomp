/** Lib_PadIssueActCmd @ 0x8004C0C8 (SLUS_009.24) [confirmed]
 * Read: depending on +0x46 (2,3,4) sends Lib_PadCmd4C, 46, 47 or 4B (DualShock configuration commands);
 * referenced by Lib_PadSetupTables.
 */
#include "common.h"

void Lib_PadCmd4C(void *, u8);
void Lib_PadCmd46(void *, u8);
void Lib_PadCmd47(void *, u8);
void Lib_PadCmd4B(void *);
void Lib_PadIssueActCmd(u8 *pad) {
    switch (pad[0x46]) {
    case 2:
        Lib_PadCmd4C(pad, pad[0x47]);
        return;
    case 3:
        Lib_PadCmd46(pad, pad[0x47]);
        return;
    case 4:
        if (pad[0x48] == 0) {
            Lib_PadCmd47(pad, pad[0x47]);
            return;
        }
        Lib_PadCmd4B(pad);
        return;
    }
}
