#include "common.h"
/** Script_Op_CallNative @ 0x8009DD80 (GAME.OVL) [confirmed]
 * Opcode 33 (0x21; entry 801161d4): u8 command number, handler and argc from 8011c254+n*8,
 * 8011d588=(mask[n]^1)&1, calls handler(pc,args), result on top of stack and thread+0x90. With thread+0x8e bit 2
 * only runs Script_CmdSetNodeTriggerEnabled, otherwise rewinds pc and returns 0. Name aligned with Script_Op_*.
 */

typedef struct { s32 (*fn)(u8 **ctx); u8 argc; u8 pad5[3]; } NativeEntry;
typedef struct { u8 pad[0x8E]; u8 flags; u8 pad8F; s32 result; } ScriptState;
extern ScriptState *D_8011D578;
extern NativeEntry *D_8011C254;
extern u16 *D_8011C280;
extern s32 *D_8011D558;
extern u8 D_8011D55C;
extern s32 D_8011D588;
extern s32 Script_Cmd_SetNodeTriggerEnabled(u8 **ctx);
extern void Script_NopPostCommandHook(void);

s32 Script_Op_CallNative(u8 **ctx) {
    u8 *p = *ctx;
    u8 idx = *p;
    NativeEntry *e = &D_8011C254[idx];
    s32 ret;
    if (!(D_8011D578->flags & 2) || e->fn == Script_Cmd_SetNodeTriggerEnabled) {
        *ctx = p + 1;
        D_8011D558 = (s32 *)((u8 *)D_8011D558 - e->argc * 4);
        D_8011D588 = (D_8011C280[idx] ^ 1) & 1;
        D_8011D55C = 0xFF;
        ret = e->fn(ctx);
        *D_8011D558 = ret;
        D_8011D578->result = ret;
        Script_NopPostCommandHook();
        return ret;
    }
    *ctx = p - 1;
    return 0;
}
