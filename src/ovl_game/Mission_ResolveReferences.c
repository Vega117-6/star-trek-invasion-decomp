#include "common.h"
/** Mission_ResolveReferences @ 0x80096070 (GAME.OVL) [confirmed]
 * Called by Mission_LoadData after Mission_FixupPointers and Script_AllocStateTables, before Script_Init:
 * Mission_ResolveScriptEntries, Mission_BuildGroupMemberLists, Mission_ResolveNodes (order verified in the
 * decompilation).
 */

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK Mission_BuildGroupMemberLists();            /* extern */
M2C_UNK Mission_ResolveNodes();                     /* extern */
M2C_UNK Mission_ResolveScriptEntries();             /* extern */

void Mission_ResolveReferences(void) {
    Mission_ResolveScriptEntries();
    Mission_BuildGroupMemberLists();
    Mission_ResolveNodes();
}
