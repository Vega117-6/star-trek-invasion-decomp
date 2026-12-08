#include "common.h"
/** Obj_AllocFromPool @ 0x80030184 (SLUS_009.24) [confirmed]
 * Pops the head of the free list 0x80065F48, appends it to the active list 0x80065F4C/0x80065F50 (links
 * +0x12C/+0x130) and writes the class in +0x16A.
 */

typedef struct PoolObj {
    u8 pad0[0x12C];
    struct PoolObj *prev;
    struct PoolObj *next;
    s32 f134;
    s32 f138;
    u8 pad13C[0x16A - 0x13C];
    u8 cls;
} PoolObj;

void Obj_LinkToClassList(PoolObj *, s32);

extern PoolObj *D_80065F48[];
extern PoolObj *D_80065F4C;
extern PoolObj *D_80065F50;
extern u16 D_80065FA4[];

PoolObj *Obj_AllocFromPool(s32 cls) {
    PoolObj *obj;
    PoolObj *tail;

    obj = NULL;
    if (D_80065F48[0] != NULL) {
        obj = D_80065F48[0];
        D_80065F48[0] = D_80065F48[0]->next;
        if (D_80065F48[0] != NULL) {
            D_80065F48[0]->prev = NULL;
        }
        tail = D_80065F50;
        *(PoolObj *volatile *)&obj->next = NULL;
        *(PoolObj *volatile *)&obj->prev = tail;
        if ((tail = *(PoolObj *volatile *)&D_80065F50) != NULL) {
            tail->next = obj;
        } else {
            D_80065F4C = obj;
        }
        D_80065F50 = obj;
        obj->cls = cls;
        if (cls != 0) {
            Obj_LinkToClassList(obj, cls);
        } else {
            obj->f138 = 0;
            obj->f134 = 0;
        }
    }
    D_80065FA4[0] += 1;
    return obj;
}
