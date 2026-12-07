/** DualArenaMenu_Close @ 0x80081E94 (FRONTEND.OVL) [confirmed]
 * Read: exit animation of the 5 widget pairs (list 0x80093CB4) and of widgets 0xF8/0xF9.
 */
#include "common.h"

extern s16 D_80093CC8[];

/* 0x20-byte primitive, in the command buffer */
typedef struct ArenaPrim {
    u32 header;
    s32 word4;
    s32 word8;
    s32 word0C;
    s32 word10;
    s32 word14;
    s32 word18;
    s16 x1C;
    s16 x1E;
} ArenaPrim;

typedef struct ArenaObj {
    u8 pad0[4];
    u16 flags;          /* +4 */
    u8 pad6[0xA];
    ArenaPrim *prim;    /* +0x10 */
} ArenaObj;

typedef struct ArenaSlot {
    u8 pad0[0xC];
    ArenaObj *obj;      /* +0xC */
} ArenaSlot;

void DualArenaMenu_Close(void *arg0, void *arg1) {
    s16 *idxPtr;
    s32 pos;
    s32 count;
    ArenaPrim *prim;
    ArenaObj *obj;

    idxPtr = D_80093CC8;
    pos = 0;
    count = 0;
    do {
        idxPtr--;
        obj = ((ArenaSlot *)(*(u8 **)((u8 *)arg0 + 4) + idxPtr[0] * 16))->obj;
        obj->flags = obj->flags | 1;
        prim = obj->prim;
        prim->word18 = pos;
        prim->word4 = (-(s32)prim->x1C) << 16;
        *((u8 *)arg1 + 0x12) = *((u8 *)arg1 + 0x12) + 1;

        idxPtr--;
        obj = ((ArenaSlot *)(*(u8 **)((u8 *)arg0 + 4) + idxPtr[0] * 16))->obj;
        obj->flags = obj->flags | 1;
        prim = obj->prim;
        pos += 6;
        prim->word18 = pos;
        prim->word10 = (s32)prim->x1E << 16;
        count += 1;
        pos += 6;
        *((u8 *)arg1 + 0x12) = *((u8 *)arg1 + 0x12) + 1;
    } while (count != 5);

    obj = *(ArenaObj **)(*(u8 **)((u8 *)arg0 + 4) + 0xF9C);
    obj->flags = obj->flags | 1;
    prim = obj->prim;
    prim->word18 = pos;
    prim->word4 = 0;
    prim->word10 = 0;
    *((u8 *)arg1 + 0x12) = *((u8 *)arg1 + 0x12) + 1;

    obj = *(ArenaObj **)(*(u8 **)((u8 *)arg0 + 4) + 0xF8C);
    obj->flags = obj->flags | 1;
    prim = obj->prim;
    pos += 8;
    prim->word18 = pos;
    prim->word4 = (-(s32)prim->x1C) << 16;
    *((u8 *)arg1 + 0x12) = *((u8 *)arg1 + 0x12) + 1;
}
