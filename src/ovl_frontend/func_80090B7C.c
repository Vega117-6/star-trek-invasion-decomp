/** Movie_WaitDecode @ 0x80090B7C (FRONTEND.OVL) [confirmed]
 * Waits for the end-of-decode flag +0x40 with timeout, prints 'time out in decoding !' and switches buffer
 */
#include "common.h"

extern s32 printf(void *);
extern s32 D_80075D0C;

typedef struct Frame {
    u16 w;
    u16 h;
    s32 pad;
} Frame;

typedef struct Movie {
    u8 pad0[0x1C];
    Frame frames[2];
    s32 index;
    u16 w;
    u16 h;
    u8 pad1[0x40 - 0x34];
    s32 done;
} Movie;

void Movie_WaitDecode(Movie *m) {
    volatile s32 timeout = 0x800000;

    if (m->done == 0) {
        do {
            timeout = timeout - 1;
            if (timeout == 0) {
                printf(&D_80075D0C);
                m->done = 1;
                m->index ^= 1;
                m->w = m->frames[m->index].w;
                m->h = m->frames[m->index].h;
            }
        } while (m->done == 0);
    }
    m->done = 0;
}
