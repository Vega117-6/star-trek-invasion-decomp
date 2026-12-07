/** Script_Op_CallFunc2 @ 0x8009E17C (GAME.OVL) [confirmed]
 * Opcode 74: like opcode 34 but on the function table 0x8011613c.
 */
#include "common.h"

struct ScriptOpEntry {
    u8 *target;     /* 0x00 */
    u8 argCount;    /* 0x04 */
    u8 pad[3];
};

extern u8 *D_8011613C;
extern u8 *D_8011D554;
extern u8 *D_8011D558;
extern u8 *D_8011D578;

s32 Script_Op_CallFunc2(u8 **arg0, u8 **arg1, s32 arg2) {
    u8 *script;
    u8 *top;
    u8 *top2;
    u8 *top3;
    u8 *top4;
    struct ScriptOpEntry *entry;

    script = *arg0;
    *arg0 = script + 1;
    top = D_8011D558;
    entry = (struct ScriptOpEntry *)(D_8011613C + *script * 8);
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
    return arg2;
}
