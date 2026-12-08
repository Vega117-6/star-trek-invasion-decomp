#include "common.h"
/** Script_Op_IssueOrder @ 0x8009DE78 (GAME.OVL) [confirmed]
 * Opcode 79: reads the order index, pops the arguments according to the order table 0x801166bc (pointer
 * 0x8011c2cc) and calls Script_QueueOrderOnTarget(pc, arguments, type, argc).
 */

typedef struct { u32 fn; u8 argc; u8 pad5[3]; } NativeEntry;
typedef struct { u8 pad[0x8E]; u8 flags; u8 pad8F; s32 result; } ScriptState;
extern ScriptState *D_8011D578;
extern NativeEntry *D_8011C2CC;
extern u16 *D_8011C260;
extern s32 *D_8011D558;
extern s32 D_8011D588;
extern s32 Script_QueueOrderOnTarget(u8 **ctx, s32 *sp, u32 fn, u32 argc);
extern void Script_NopPostCommandHook(void);

s32 Script_Op_IssueOrder(u8 **ctx) {
    u8 *p;
    u8 idx;
    NativeEntry *e;
    s32 ret;
    if (!(D_8011D578->flags & 2)) {
        p = *ctx;
        *ctx = p + 1;
        idx = *p;
        e = &D_8011C2CC[idx];
        D_8011D558 = (s32 *)((u8 *)D_8011D558 - e->argc * 4);
        D_8011D588 = (D_8011C260[idx] ^ 1) & 1;
        ret = Script_QueueOrderOnTarget(ctx, D_8011D558, e->fn, e->argc);
        *D_8011D558 = ret;
        D_8011D578->result = ret;
        Script_NopPostCommandHook();
        return ret;
    }
    (*ctx)--;
    return 0;
}
