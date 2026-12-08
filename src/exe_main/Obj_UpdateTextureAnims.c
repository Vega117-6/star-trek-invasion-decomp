#include "common.h"
/** Obj_UpdateTextureAnims @ 0x80019C3C (SLUS_009.24) [guessed]
 * verified: array at obj+0x148 {n, 8-byte elements: flag, short value +4, short step +6}; flag 1 up (stop at
 * 0x700), 2 down, 8 bounce, 0x20 = rewrite: value>>8 (0..7) selects one of 8 words in a 36-byte entry of table
 * 0x8005C9FC+idx*100 and writes it to the entry's target address; that it is texture UV/CLUT is a hypothesis.
 */

typedef struct TexSlot {
    s32 *dst;
    s32 frames[8];
} TexSlot;

typedef struct TexGroup {
    s32 count;
    TexSlot *slots;
} TexGroup;

typedef struct TexAnim {
    u32 flags;
    s16 pos;
    s16 speed;
} TexAnim;

typedef struct TexAnimSet {
    s32 count;
    TexAnim *anims;
} TexAnimSet;

typedef struct TexTable {
    TexGroup *groups;
    u8 pad[0x60];
} TexTable;

typedef struct Obj {
    u8 pad0[0x148];
    TexAnimSet *texAnims;
    u8 pad1[0x14];
    s16 texTable;
} Obj;

extern TexTable D_8005C9FC[];

void Obj_UpdateTextureAnims(Obj *obj) {
    TexAnimSet *set;
    TexAnim *anim;
    TexGroup *group;
    TexSlot *slot;
    s32 i, j;
    s32 frame;

    set = obj->texAnims;
    if (set != 0) {
        anim = set->anims;
        group = D_8005C9FC[obj->texTable].groups;
        for (i = 0; i < obj->texAnims->count; group++, anim++, i++) {
            if (anim->flags & 0x20) {
                frame = (s8)(anim->pos >> 8);
                slot = group->slots;
                for (j = 0; j < group->count; j++, slot++) {
                    *slot->dst = slot->frames[frame];
                }
                anim->flags &= ~0x20;
            }
            if (!(anim->flags & 0x10)) {
                if (anim->flags & 1) {
                    anim->pos += anim->speed;
                    if (anim->pos >= 0x700) {
                        anim->pos = 0x700;
                        anim->flags = 0x10;
                    }
                } else if (anim->flags & 2) {
                    anim->pos -= anim->speed;
                    if (anim->pos <= 0) {
                        anim->pos = 0;
                        anim->flags = 0x10;
                    }
                } else if (anim->flags & 8) {
                    anim->pos += anim->speed;
                    if (anim->speed < 0) {
                        if (anim->pos <= 0) {
                            anim->pos = 0;
                            anim->speed *= -1;
                        }
                    } else if (anim->pos >= 0x700) {
                        anim->pos = 0x700;
                        anim->speed *= -1;
                    }
                }
                anim->flags |= 0x20;
            }
        }
    }
}
