/** MemCardSync @ 0x800928D4 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: with mode 0 waits for the command to end, otherwise polls; returns command and result
 */
#include "common.h"

typedef struct { volatile s32 cmd; volatile s32 result; volatile s32 done; } McState;
extern McState D_800AFBC8;
extern volatile s32 D_800AFC10;
extern volatile s32 D_800AFC14;
#define ADDR(T, G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
s32 MemCardSync(s32 mode, s32 *cmd, s32 *result) {
    s32 oldcmd, oldresult;
    McState *p = ADDR(McState, D_800AFBC8);
    if (p->cmd == 0 && p->done == 0) return -1;
    oldcmd = p->cmd;
    oldresult = p->result;
    if (mode == 0) {
        if (p->done == 0) {
            volatile s32 *bp = &p->done;
            do {} while (*bp == 0);
        }
        if (result) *result = *ADDR(volatile s32, D_800AFC14);
        if (cmd) *cmd = *ADDR(volatile s32, D_800AFC10);
        ADDR(McState, D_800AFBC8)->done = 0;
        return 1;
    }
    if (p->done == 0) {
        if (result) *result = oldresult;
        if (cmd) *cmd = oldcmd;
        return 0;
    }
    if (result) *result = *ADDR(volatile s32, D_800AFC14);
    if (cmd) *cmd = *ADDR(volatile s32, D_800AFC10);
    p->done = 0;
    return 1;
}
