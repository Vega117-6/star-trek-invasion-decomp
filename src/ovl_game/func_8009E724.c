#include "common.h"
/** Script_Op_PushRandomPathSet @ 0x8009E724 (GAME.OVL) [confirmed]
 * Opcode 84 (entry 0x801162a0): reads u8 i and pushes 0x8011c25c+i*0xc (section 17); Path_ResolveRandomNode
 * (80081aa4) checks the range of that table and picks a random node. 0 uses in the DSMs (section 17 has 1
 * record, in MISS3, never usable).
 */

typedef struct { s32 a, b, c; } PathSet;

extern PathSet *D_8011C25C;
extern s32 *D_8011D558;

s32 Script_Op_PushRandomPathSet(u8 **pc, void *self, s32 ret) {
    s32 *sp;
    u8 *p;

    sp = D_8011D558++;
    p = *pc;
    *pc = p + 1;
    *sp = (s32)&D_8011C25C[*p];
    return ret;
}
