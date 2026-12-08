#include "common.h"
/** Movie_Draw @ 0x80042298 (SLUS_009.24) [confirmed]
 * Read: exits if 0x8006978C; under the critical section takes the parameters of the current MOVIE request and
 * draws the frame with Movie_SetBorder. Called from Gfx_EndFrame.
 */

typedef struct MovieBuf {
    u8 pad0[4];
    u16 x;
    u16 y;
    u8 pad8[4];
    u8 sector;
} MovieBuf;

typedef struct Movie {
    u8 pad0[4];
    volatile u16 cur;
    u8 pad6[2];
    u16 count;
    u16 total;
    u8 padC[3];
    volatile u8 slot;
    u8 pad10[2];
    u16 flags;
    u8 pad14[4];
    MovieBuf *buf[2];
} Movie;

typedef struct MovieSrc {
    u8 pad0[8];
    u8 kind;
    u8 pad9[7];
    Movie *movie;
} MovieSrc;

typedef struct Vec2 {
    u16 x;
    u16 y;
} Vec2;

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void Movie_SetBorder(MovieBuf *b);
extern s32 Cd_ReadStatus(s32 v);

extern s32 D_8006978C;
extern MovieSrc *D_80056C48;
extern s32 D_800697A4;
extern MovieBuf *D_800697C4[];
extern u8 D_80056C84[];
Movie *D_80056C80;
s32 D_80056C90;

void Movie_Draw(Vec2 *pos, u16 x, u16 y) {
    Movie *m;
    MovieBuf *b;
    u16 count;

    if (D_8006978C != 0) {
        return;
    }
    EnterCriticalSection();
    if (D_80056C80 == 0 && D_80056C48 != 0 && D_80056C48->kind == 1) {
        D_80056C80 = D_80056C48->movie;
    }
    ExitCriticalSection();
    m = D_80056C80;
    if (m == 0 || (m->flags & 3) != 0) {
        return;
    }
    if (m->cur > m->total || m->cur > m->count) {
        if ((m->count | (s8)*(volatile u8 *)D_80056C84) == 0) {
            return;
        }
        b = m->buf[D_800697A4];
        b->x = x;
        b->y = y;
        Movie_SetBorder(b);
        b->x = b->x + pos->x;
        b->y = b->y + pos->y;
        EnterCriticalSection();
        if (D_80056C84[m->slot] == 0) {
            if (Cd_ReadStatus(D_80056C90) == 2) {
                ExitCriticalSection();
done:
                D_80056C80 = 0;
                D_80056C90 |= 0x80000000;
                return;
            }
            b->sector = m->buf[D_800697A4 ^ 1]->sector;
        } else {
            b->sector = m->slot;
            count = m->count + 1;
            m->slot = (m->slot + 1) & 3;
            m->count = count;
        }
        D_800697C4[D_800697A4 * 7] = b;
        ExitCriticalSection();
    } else {
        goto done;
    }
}

u8 D_80056C84[4];
