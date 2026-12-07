/** Score_UpdateEnterInitials @ 0x8009ABE0 (GAME.OVL) [confirmed]
 * String 'Enter Initials'; installed by Score_ResolveRecordTies, calls Score_StoreRecordEntry and draws with
 * Text_DrawCentered.
 */
#include "common.h"

typedef struct Tbl { char c[32]; } Tbl;

typedef struct Rec {
    u8 pad0[0x30];
    s16 state[2];     /* 0x30 */
    u8 pad1[4];
    s16 busy;         /* 0x38 */
} Rec;

typedef struct Entry {
    s16 letter[3];    /* 0x00 */
    u8 pad0[2];
    s16 x;            /* 0x08 */
    s16 y;            /* 0x0A */
    s16 cursor;       /* 0x0C */
    s16 id;           /* 0x0E */
    Rec *rec;         /* 0x10 */
    u8 pad2[0x2C - 0x14];
    s16 lastTime;     /* 0x2C */
} Entry;

typedef struct Pad { s32 held; s32 pad; s32 pressed; } Pad;

typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x4C];
    void (*done)(Obj *);   /* 0x4C */
    u8 pad1[4];
    Entry entry;           /* 0x54 */
};

extern Tbl D_8006C864;
extern char D_8006C884[];
extern char D_8005BBE8[];
extern char *D_8004F880;
extern Pad *D_80058C9C;
extern s16 D_80058DCC;
extern s16 D_80058DCA;
extern s16 D_8005BD64;
extern s32 D_800569BC;
extern s16 D_80065FBC[];

void Text_SetFont(s32 f);
void Text_SetColor(u32 c);
s32 Text_DrawCentered(char *s, s32 y);
s32 Text_Draw(char *s, s32 x, s32 y);
s32 Text_GetWidth(char *s);
void Score_StoreRecordEntry(Entry *e, char *chars);

void Score_UpdateEnterInitials(Obj *self) {
    Tbl tbl = D_8006C864;
    Entry *e = &self->entry;
    s32 y;
    s32 x;
    s16 idx;
    s16 xx;
    s32 yy;
    s16 width;

    D_80065FBC[0] = 0;
    if (e->id == D_80058DCC) {
        Text_SetFont(2);
        Text_SetColor(0xE05322);
        y = (u16)e->y;
        if (D_80058DCA == 2 && D_8005BD64 == 1) {
            x = Text_DrawCentered(D_8004F880, (s16)y);
        } else {
            x = Text_Draw(D_8004F880, e->x, (s16)y);
        }
        x += 0xE;
        if (D_80058DCA == 2 && D_8005BD64 == 1) {
            x = 0x66;
            y += 0x10;
        }
        D_8005BBE8[1] = 0;
        Text_SetColor(0x808080);
        D_8005BBE8[0] = tbl.c[e->letter[0]];
        if ((u8)D_8005BBE8[0] == 0x83 && e->cursor > 0) {
            D_8005BBE8[0] = 0x20;
        }
        Text_SetColor(0xFFFFFF);
        width = (0x12 - Text_GetWidth(D_8005BBE8)) >> 1;
        Text_Draw(D_8005BBE8, (s16)x + width, (s16)y);
        Text_Draw(D_8006C884, xx = (s16)x, (s16)y + 3);
        Text_Draw(D_8006C884, xx + 7, (s16)y + 3);
        Text_Draw(D_8006C884, xx + 9, (s16)y + 3);

        x += 0x12;
        if (e->cursor > 0) {
            Text_SetColor(0xFFFFFF);
            D_8005BBE8[0] = tbl.c[e->letter[1]];
            if ((u8)D_8005BBE8[0] == 0x83 && e->cursor >= 2) {
                D_8005BBE8[0] = 0x20;
            }
            width = (0x12 - Text_GetWidth(D_8005BBE8)) >> 1;
        Text_Draw(D_8005BBE8, (s16)x + width, (s16)y);
        }
        Text_SetColor(0xFFFFFF);
        xx = (s16)x;
        y = (s16)y;
        Text_Draw(D_8006C884, xx = (s16)x, (s16)y + 3);
        Text_Draw(D_8006C884, xx + 7, (s16)y + 3);
        Text_Draw(D_8006C884, xx + 9, (s16)y + 3);

        x += 0x12;
        if (e->cursor >= 2) {
            Text_SetColor(0x808080);
            D_8005BBE8[0] = tbl.c[e->letter[2]];
            width = (0x12 - Text_GetWidth(D_8005BBE8)) >> 1;
        Text_Draw(D_8005BBE8, (s16)x + width, (s16)y);
        }
        Text_SetColor(0xFFFFFF);
        xx = (s16)x;
        Text_Draw(D_8006C884, xx = (s16)x, (s16)y + 3);
        Text_Draw(D_8006C884, xx + 7, (s16)y + 3);
        Text_Draw(D_8006C884, xx + 9, (s16)y + 3);
        if (D_80058C9C->pressed & 0x4000) {
            if (e->letter[e->cursor] == 0x1B) {
                if (e->cursor > 0) {
                    e->cursor--;
                }
            } else {
                if (e->letter[e->cursor] == 0x1D) {
                    for (idx = e->cursor; idx < 3; idx++) {
                        e->letter[idx] = 0x1C;
                    }
                    e->cursor = 2;
                }
                e->cursor++;
                if (e->cursor >= 3) {
                    e->rec->state[D_80058DCC] = 2;
                    Score_StoreRecordEntry(e, tbl.c);
                    if (e->rec->state[0] != 1 && e->rec->state[1] != 1) {
                        e->rec->busy = 0;
                    }
                    self->done(self);
                    goto end;
                }
            }
            e->lastTime = 0;
        } else if (D_80058C9C->held & 0x10) {
            if (D_800569BC - e->lastTime < 3) goto end;
            e->letter[e->cursor]++;
            if (e->letter[e->cursor] >= 0x1E) {
                e->letter[e->cursor] = 0;
            }
            e->lastTime = D_800569BC;
        } else if (D_80058C9C->held & 0x40) {
            if (D_800569BC - e->lastTime < 3) goto end;
            e->letter[e->cursor]--;
            if (e->letter[e->cursor] < 0) {
                e->letter[e->cursor] = 0x1D;
            }
            e->lastTime = D_800569BC;
        }
    }
end:
    D_80065FBC[0] = 1;
}
