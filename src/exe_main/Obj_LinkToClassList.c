#include "common.h"
/** Obj_LinkToClassList @ 0x80030264 (SLUS_009.24) [confirmed]
 * Head insertion into the doubly linked list for the class (head 0x80065F54+class*8, object link +0x134 = next,
 * +0x138 = prev). Called from Obj_AllocFromPool.
 */

extern u8 D_80065F54[];

void Obj_LinkToClassList(u8 *obj, s32 cls) {
    cls <<= 3;
    if (*(u8 **)(D_80065F54 + cls) != 0) {
        *(s32 *)(obj + 0x134) = *(s32 *)(*(u8 **)(D_80065F54 + cls) + 0x134);
        *(u8 **)(*(u8 **)(D_80065F54 + cls) + 0x134) = obj;
    }
    *(u8 **)(obj + 0x138) = *(u8 **)(D_80065F54 + cls);
    *(u8 **)(D_80065F54 + cls) = obj;
}
