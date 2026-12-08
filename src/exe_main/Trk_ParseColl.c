#include "common.h"
/** Trk_ParseColl @ 0x8002B23C (SLUS_009.24) [confirmed]
 * Copies the COLL header (2 shorts at +0/+2, two unaligned words at +4 and +8), allocates the 0x28-byte root
 * (+0xC) with 16 bytes of unaligned bounding and node count at +0x10. If 0, reads the lists with
 * Trk_ReadCollLists; otherwise allocates nodes of 0x28 (+0x14) and reads bounding and lists for each. Only
 * caller: Trk_LoadColl.
 */

typedef struct B8 { u8 b[8]; } B8;
typedef struct CollItem { B8 a; B8 c; s32 pad[1]; } CollItem;
typedef struct CollSub { B8 a; B8 b; s32 count; CollItem *items; u8 rest[0x10]; } CollSub;
typedef struct Coll { s16 count; s16 id; B8 data; CollSub *sub; } Coll;
extern void *Mem_Alloc(s32 size);
extern void memset_80042F00(void *p, s32 v, s32 n);
extern void Trk_ReadCollLists(void *p, u8 **cur);
void Trk_ParseColl(Coll *dst, u8 *src) {
    u8 *cur = src;
    CollSub *sub;
    dst->count = *(u16 *)cur;
    cur += 2;
    dst->id = *(u16 *)cur;
    cur += 2;
    *(B8 *)((u8 *)dst + 4) = *(B8 *)cur;
    cur += 8;
    if (dst->count != 0) {
        dst->sub = Mem_Alloc(0x28);
        memset_80042F00(dst->sub, 0, 0x28);
        sub = dst->sub;
        sub->a = *(B8 *)cur;
        cur += 8;
        dst->sub->b = *(B8 *)cur;
        cur += 8;
        dst->sub->count = *(s32 *)cur;
        cur += 4;
        if (dst->sub->count != 0) {
            CollItem *item;
            s32 i;
            dst->sub->items = Mem_Alloc(dst->sub->count * 0x28);
            memset_80042F00(dst->sub->items, 0, 0x28);
            item = dst->sub->items;
            for (i = 0; i < dst->sub->count; i++) {
                item->a = *(B8 *)cur;
                cur += 8;
                item->c = *(B8 *)cur;
                cur += 8;
                Trk_ReadCollLists(item, &cur);
                item = (CollItem *)((u8 *)item + 0x28);
            }
        } else {
            Trk_ReadCollLists(dst->sub, &cur);
        }
    }
}
