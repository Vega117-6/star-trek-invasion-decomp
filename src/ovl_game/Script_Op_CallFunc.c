#include "common.h"
/** Script_Op_CallFunc @ 0x8009DF60 (GAME.OVL) [confirmed]
 * Opcode 34: calls the script function at the byte index of table 0x80116138: saves argc, pc, frame and
 * constants 0x8011d554 on the stack, new frame, constants = pc + u16, depth thread+0x8d++.
 */

struct ScriptOpEntry {
    u8 *target;     /* 0x00 */
    u8 argCount;    /* 0x04 */
    u8 pad[3];
};

extern u8 *D_80116138;
extern u8 *D_8011D554;
extern u8 *D_8011D558;
extern u8 *D_8011D578;

s32 Script_Op_CallFunc(u8 **arg0, u8 **arg1, s32 arg2) {
    u8 *script;
    u8 *top;
    u8 *top2;
    u8 *top3;
    u8 *top4;
    struct ScriptOpEntry *entry;

    script = *arg0;
    *arg0 = script + 1;
    entry = (struct ScriptOpEntry *)(D_80116138 + *script * 8);
    if (entry->target != NULL) {
        top = D_8011D558;
        D_8011D558 = top + 4;
        *(s32 *)top = entry->argCount;
        top2 = D_8011D558;
        D_8011D558 = top2 + 4;
        *(u8 **)top2 = *arg0;
        top3 = D_8011D558;
        D_8011D558 = top3 + 4;
        *(u8 **)top3 = *arg1;
        top4 = D_8011D558;
        D_8011D558 = top4 + 4;
        *(u8 **)top4 = D_8011D554;
        *arg0 = entry->target;
        *arg1 = D_8011D558 - (entry->argCount * 4 + 0x10);
        D_8011D554 = *arg0 + *(u16 *)*arg0;
        *arg0 += 2;
        D_8011D578[0x8D] += 1;
    }
    return arg2;
}
