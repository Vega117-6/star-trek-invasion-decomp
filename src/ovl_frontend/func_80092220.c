#include "common.h"
/** MemCardReadFile @ 0x80092220 (FRONTEND.OVL) [confirmed]
 * libmcrd API (chan, file, adrs, ofs, bytes): strings Access Denied. : system busy / file already open / invalid
 * data size align / invalid offset value align, 128-byte alignment checks, state 3 and callback
 * Lib_McrdReadFileEvent.
 */

typedef struct McFile { s32 busy; s32 result; s32 step; s32 chan; s32 fd; s32 offset; s32 size; void *buf; char path[64]; } McFile;
extern char D_80075E1C[], D_80075E68[], D_80075E94[], D_80075EC4[];
s32 printf(const char *, ...);
char *strcat(char *, const char *);
void Lib_McrdPushEvent(void (*)(void), ...);
void Lib_McrdReadFileEvent(void);
void Lib_McrdMakePath(s32, char *);
extern McFile D_800AFBC8;
s32 MemCardReadFile(s32 chan, char *name, void *buf, s32 offset, s32 size) {
    McFile *p = (McFile *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    char *msg;
    if (*(volatile s32 *)&p->busy > 0) {
        msg = D_80075EC4;
    } else if (p->fd >= 0) {
        msg = D_80075E1C;
    } else if (size & 0x7F) {
        msg = D_80075E68;
    } else if (offset & 0x7F) {
        msg = D_80075E94;
    } else {
        Lib_McrdMakePath(chan, p->path);
        strcat(p->path, name);
        p->busy = 3;
        p->result = 0;
        p->step = 0;
        p->offset = offset;
        p->buf = buf;
        p->size = size;
        p->chan = chan;
        Lib_McrdPushEvent(Lib_McrdReadFileEvent);
        return 1;
    }
    printf(msg);
    return 0;
}
