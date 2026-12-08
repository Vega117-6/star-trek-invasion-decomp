#include "common.h"
/** Script_Execute @ 0x8009ED84 (GAME.OVL) [confirmed]
 * Interpreter loop: reads a byte at pc +0x10 and calls the handler from opcode table 0x80116150 until it returns
 * 0.
 */

typedef struct ScriptCtx { u8 pad0[8]; s32 *args; u8 pad1[4]; u8 *pc; u8 pad2[0x79]; u8 active; u8 flags; } ScriptCtx;
extern u8 D_8011D584;
typedef s32 (*OpFn)(u8 **pc, s32 **args, s32 prev);
extern OpFn D_80116150[];
u8 Script_Execute(ScriptCtx *ctx) {
    s32 result = 1;
    u8 **pcp = &ctx->pc;
    s32 **ap = &ctx->args;
    while (result != 0) {
        u8 op = *(*pcp)++;
        result = (*(OpFn *)((u8 *)D_80116150 + (op << 2)))(pcp, ap, result);
    }
    ctx->flags &= 0xFD;
    if (ctx->active == 0) return D_8011D584;
    return 0;
}
