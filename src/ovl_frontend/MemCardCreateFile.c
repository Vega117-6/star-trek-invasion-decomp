#include "common.h"
/** MemCardCreateFile @ 0x800929F0 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: open with creation and block count, then close
 */

typedef struct McFile { s32 busy; s32 result; s32 step; s32 chan; s32 fd; s32 offset; s32 size; void *buf; char path[64]; } McFile;
extern char D_80075D74[], D_80075EC4[];
s32 printf(const char *, ...);
char *strcat(char *, const char *);
void Lib_McrdPushEvent(void (*)(void), ...);
void Lib_McrdAcceptEvent(void);
void Lib_McrdMakePath(s32, char *);
s32 MemCardCallback(s32);
s32 open(char *, s32);
s32 close(s32);
extern McFile D_800AFBC8;
extern s32 D_800AFBC4;
extern s32 D_800AFBD4;
extern volatile s32 D_800AFBD0;
extern s32 D_800AFC14;
extern s32 D_800AFC1C;
s32 MemCardCreateFile(s32 chan, char *name, s32 blocks) {
    McFile *p = (McFile *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    volatile McFile *g;
    char path[32];
    s32 r;
    s32 i;
    s32 res;
    s32 fd;
    do { i = 0; } while (0);
    if (p->busy != 0) {
        printf(D_80075EC4);
        return -1;
    }
    chan = chan + ((u32)name >> 31 >> 1 >> 1);
    Lib_McrdMakePath(chan, path);
    strcat(path, name);
    *(volatile s32 *)&D_800AFBC4 = D_800AFBC4 | (1 << p->chan);
    fd = open(path, 1);
    if (fd >= 0) {
        close(fd);
        return 6;
    }
    if (0) {
r7:
        return 7;
    }
    blocks <<= 16;
    g = p;
    p = (McFile *)2;
    do {
loop:
        fd = open(path, blocks | 0x200);
        if (fd >= 0) goto ok;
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
        if (res == 0) goto r7;
    } while (res == 3);
    if (res == (s32)p && ({ do { do { i++; } while (0); } while (0); i; }) < 4) goto loop;
    if (res == 0) r = 5;
    return r;
ok:
    close(fd);
    return 0;
}
