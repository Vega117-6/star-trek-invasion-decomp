#include "common.h"
/** DualAiMenu_MoveCursor @ 0x80081B48 (FRONTEND.OVL) [confirmed]
 * Read: Menu_CycleItem on list 0x80093CA0 for the chosen entry and moves the frames (widgets 0x10D-0x10F) to the
 * new row.
 */

typedef struct MenuBuf {
    s32 pad0[3];
    s32 a;
    s32 b;
} MenuBuf;

typedef struct MenuObjInner {
    u8 pad[0x10];
    s32 *buf;
} MenuObjInner;

typedef struct MenuObj {
    u8 pad0[4];
    u16 flags;
    u8 pad6[0x12];
    MenuObjInner *inner;
} MenuObj;

typedef struct MenuEntry {
    u8 pad0[4];
    s16 first;
    s16 second;
    u8 pad8[4];
    MenuObj *obj;
} MenuEntry;

typedef struct MenuRoot {
    u8 pad0[4];
    u8 *entries;
} MenuRoot;

typedef struct MenuState {
    u8 pad0[0x10];
    s16 selected;
} MenuState;

extern s16 D_80093C94[];
extern s16 D_80093CA0[];
extern s16 Menu_CycleItem(s16 *, s16);

#define ENTRY(root, i) ((MenuEntry *)((root)->entries + ((i) << 4)))
#define OBJBUF(root, off) (((MenuObj *)(*(s32 *)((root)->entries + (off))))->inner->buf)

void DualAiMenu_MoveCursor(MenuRoot *root, MenuState *st) {
    s16 *p;
    MenuEntry *e;
    s32 saved;
    s32 v;
    s32 w;
    s32 *buf;
    s16 sel;
    MenuObj *obj;
    s32 *buf2;

    sel = st->selected;
    p = D_80093C94;
    while (*p++ != sel) {
    }
    e = ENTRY(root, *p);
    obj = e->obj;
    obj->flags |= 1;
    buf = obj->inner->buf;
    saved = buf[0];
    v = e->first << 16;
    buf[0] = v;
    buf[1] = v;
    sel = Menu_CycleItem(D_80093CA0, st->selected);
    st->selected = sel;
    p = D_80093C94;
    while (*p++ != sel) {
    }
    e = ENTRY(root, *p);
    buf = e->obj->inner->buf;
    w = e->second << 16;
    buf[0] = saved;
    buf[1] = saved;
    buf += 3;
    buf[0] = w;
    buf[1] = w;
    buf2 = OBJBUF(root, 0x10DC);
    buf2[4] = w;
    buf2[3] = w;
    buf2 = OBJBUF(root, 0x10EC);
    buf2[4] = w;
    buf2[3] = w;
    buf2 = OBJBUF(root, 0x10FC);
    buf2[4] = w;
    buf2[3] = w;
}
