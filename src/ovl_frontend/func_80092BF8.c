/** MemCardDeleteFile @ 0x80092BF8 (FRONTEND.OVL) [guessed]
 * libmcrd (chan, file): Lib_McrdMakePath + strcat, synchronous erase() with Lib_McrdAcceptEvent and retries;
 * strings Access Denied. : system busy / event multiple open.
 */
#include "common.h"

typedef struct McFile { s32 busy; s32 result; s32 step; s32 chan; s32 fd; s32 offset; s32 size; void *buf; char path[64]; } McFile;
extern char D_80075D74[], D_80075EC4[];
s32 printf(const char *, ...);
char *strcat(char *, const char *);
void Lib_McrdPushEvent(void (*)(void), ...);
void Lib_McrdAcceptEvent(void);
void Lib_McrdMakePath(s32, char *);
s32 MemCardCallback(s32);
s32 erase(char *);
extern McFile D_800AFBC8;
extern s32 D_800AFBC4;
extern s32 D_800AFBD4;
extern volatile s32 D_800AFBD0;
extern s32 D_800AFC14;
extern s32 D_800AFC1C;
s32 MemCardDeleteFile(s32 chan, char *name) {
    McFile *p = (McFile *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    volatile McFile *g;
    char path[32];
    s32 r;
    s32 i;
    s32 res;
    do { i = 0; } while (0);
    if (p->busy != 0) {
        printf(D_80075EC4);
        return -1;
    }
    chan = chan + ((u32)name >> 31 >> 1 >> 1);
    do { do { Lib_McrdMakePath(chan, path); } while (0); } while (0);
    strcat(path, name);
    g = p;
    p = (McFile *)2;
    D_800AFBC4 |= 1 << g->chan;
loop:
        r = erase(path);
        if (r != 0) goto ok;
        D_800AFC1C = MemCardCallback(0);
        if (g->busy > 0) {
            printf(D_80075D74);
        } else {
            g->busy = (s32)p;
            g->result = 0;
            g->step = 0;
            D_800AFBD4 = chan;
            Lib_McrdPushEvent(Lib_McrdAcceptEvent);
        }
        if (g->busy != 0 || g->step != 0) {
            g->busy;
            g->result;
            if (g->step == 0) {
                do {} while (*(volatile s32 *)((u32)&D_800AFBD0 >> 31 >> 1 | (u32)&D_800AFBD0) == 0);
            }
            { s32 *rp = &r; *rp = *(volatile s32 *)((u32)&D_800AFC14 >> 31 >> 1 | (u32)&D_800AFC14); }
            g->step = 0;
        }
        MemCardCallback(D_800AFC1C);
        res = r;
        if (res == 3) goto loop;
        if (res == (s32)p && ({ do { i++; } while (0); i; }) < 4) goto loop;
    if (res == 0) r = 5;
    return r;
ok:
    return 0;
}
