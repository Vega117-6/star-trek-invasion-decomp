#include "common.h"
/** Mission_ResolveScriptEntry @ 0x80095F98 (GAME.OVL) [confirmed]
 * Writes into {ptr,argc}: argc = byte +0xd of the entry, ptr = bytecode base + u16(+0xa)*2 (0xFFFF = 0); base
 * 8011c2b0 for the section 9 table, 8011c28c for section 12's (distinguished by Mission_IsSecondaryScriptEntry).
 */

typedef struct { s32 ptr; u8 kind; } Out;
typedef struct { u8 pad[0xA]; u16 idx; u8 pad2; u8 kind; } In;
extern s32 D_8011C28C;
extern s32 D_8011C2B0;
s32 Mission_IsSecondaryScriptEntry(In *in);
void Mission_ResolveScriptEntry(In *in, Out *out) {
    s32 base;
    if (Mission_IsSecondaryScriptEntry(in) & 0xFF) {
        base = D_8011C28C;
    } else {
        base = D_8011C2B0;
    }
    out->kind = in->kind;
    if (in->idx != 0xFFFF) {
        out->ptr = base + in->idx * 2;
    } else {
        out->ptr = 0;
    }
}
