#include "common.h"
/** MemCardWriteData @ 0x8009202C (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: asynchronous write with the same checks as MemCardReadData
 */

typedef struct { s32 busy; s32 result; s32 step; s32 chan; s32 fd; s32 ofs; s32 size; s32 buf; } McCtl;
extern s32 D_800AFBD8;
extern char D_80075D74[], D_80075E44[], D_80075E68[], D_80075E94[];
extern void Lib_McrdWriteEvent(void);
extern void Lib_McrdPushEvent(void (*)(void));
extern int printf(const char *, ...);

s32 MemCardWriteData(s32 buf, s32 ofs, s32 size) {
    s32 *fd = (s32 *)((u32)&D_800AFBD8 >> 31 >> 1 | (u32)&D_800AFBD8);
    McCtl *c;
    char *msg;

    if (*fd < 0) {
        msg = D_80075E44;
    } else {
        c = (McCtl *)((u32)(fd - 4) >> 31 >> 1 | (u32)(fd - 4));
        if (fd[-4] > 0) {
            msg = D_80075D74;
        } else if (size & 0x7F) {
            msg = D_80075E68;
        } else if (!(ofs & 0x7F)) {
            fd[-4] = 6;
            c->result = 0;
            c->step = 0;
            c->ofs = ofs;
            c->buf = buf;
            c->size = size;
            Lib_McrdPushEvent(Lib_McrdWriteEvent);
            return 1;
        } else {
            msg = D_80075E94;
        }
    }
    printf(msg);
    return 0;
}
