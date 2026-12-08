#include "common.h"
/** ScreenAdjust_ApplyAndClose @ 0x8007E148 (FRONTEND.OVL) [confirmed]
 * Writes the chosen offset to ctx+0x34/0x38 and to option +0x10/+0x12 (0x8005BD50/52, used as DISPENV position
 * in Frontend_Main) and animates the exit
 */

typedef struct Pos {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s16 f1C;
    s16 f1E;
} Pos;

typedef struct Item {
    u8 pad0[0x10];
    Pos *pos;
    u8 pad1[4];
    struct Item *link;
} Item;

typedef struct Menu {
    u8 p0[0x62C];
    Item *i62C;
    u8 p1[0xC];
    Item *i63C;
    u8 p2[0xC];
    Item *i64C;
    u8 p3[6];
    s16 s656;
    u8 p4[4];
    Item *i65C;
    u8 p5[4];
    s16 s664;
    u8 p6[6];
    Item *i66C;
    u8 p7[6];
    s16 s676;
    u8 p8[4];
    Item *i67C;
    u8 p9[4];
    s16 s684;
    u8 p10[6];
    Item *i68C;
    u8 p11[0xC];
    Item *i69C;
    u8 p12[0xC];
    Item *i6AC;
    u8 p13[0xC];
    Item *i6BC;
} Menu;

typedef struct Cursor {
    u8 pad0[8];
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 x;
    u16 y;
} Cursor;

typedef struct Screen {
    u8 pad0[4];
    Menu *menu;
    u8 pad1[8];
    Cursor *cur;
    u8 pad2[0x20];
    Cursor *c34;
    Cursor *c38;
} Screen;

typedef struct Src {
    u8 pad0[4];
    struct { u8 pad[4]; u16 x; u16 y; } *p;
    u8 pad1[0xA];
    u8 count;
} Src;

#define ITEM(m, o) (*(Item **)((m) + (o)))
#define SHORT(m, o) (*(s16 *)((m) + (o)))

void ScreenAdjust_ApplyAndClose(Screen *scr, Src *src) {
    s32 flags;
    Menu *menu;
    Item *item;
    Pos *pos;
    Pos *pos2;
    s32 v;
    Cursor *c;
    struct { u8 pad[4]; u16 x; u16 y; } *p;

    p = src->p;
    c = scr->c34;
    c->a = p->x;
    c->b = p->y;
    c = scr->c38;
    c->a = p->x;
    c->b = p->y;
    scr->cur->x = p->x;
    scr->cur->y = p->y;
    flags = 0;

    {
        Menu *m = scr->menu;
        Pos *q;
        Pos *r;
        s32 t;
        item = m->i65C;
        q = item->pos;
        q->f10 = q->f1E << 16;
        src->count++;
        r = item->link->pos;
        t = m->s656 << 16;
        r->f10 = t;
        if (r->fC != t) {
            flags = 8;
            src->count++;
        }
    }
    {
        Menu *m = scr->menu;
        Pos *q;
        s32 t;
        item = m->i66C;
        q = item->pos;
        q->f4 = q->f1C << 16;
        src->count++;
        q = item->link->pos;
        t = m->s664 << 16;
        q->f4 = t;
        if (q->f0 != t) {
            flags = 8;
            src->count++;
        }
    }
    {
        Menu *m = scr->menu;
        Pos *q;
        Pos *r;
        s32 t;
        item = m->i67C;
        q = item->pos;
        q->f10 = -q->f1E << 16;
        src->count++;
        r = item->link->pos;
        t = m->s676 << 16;
        r->f10 = t;
        if (r->fC != t) {
            flags = 8;
            src->count++;
        }
    }
    {
        Menu *m = scr->menu;
        Pos *q;
        s32 t;
        item = m->i68C;
        q = item->pos;
        q->f4 = -q->f1C << 16;
        src->count++;
        q = item->link->pos;
        t = m->s684 << 16;
        q->f4 = t;
        if (q->f0 != t) {
            flags = 8;
            src->count++;
        }
    }

    item = scr->menu->i64C;
    pos = item->pos;
    pos->f18 = flags;
    pos->f4 = 0;
    pos->f10 = 0;
    item = scr->menu->i6BC;
    pos = item->pos;
    flags += 0xC;
    pos->f18 = flags;
    pos->f4 = 0;
    pos->f10 = 0;
    pos = scr->menu->i6AC->pos;
    flags += 4;
    pos->f18 = flags;
    pos->f10 = -pos->f1E << 16;
    pos = scr->menu->i69C->pos;
    flags += 4;
    pos->f18 = flags;
    pos->f4 = 0;
    pos->f10 = 0;
    item = scr->menu->i63C;
    pos = item->pos;
    flags += 4;
    pos->f18 = flags;
    pos->f4 = -pos->f1C << 16;
    item = scr->menu->i62C;
    pos = item->pos;
    flags += 8;
    pos->f18 = flags;
    pos->f4 = -pos->f1C << 16;
    src->count += 6;
}
