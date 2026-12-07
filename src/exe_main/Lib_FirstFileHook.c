/** Lib_FirstFileHook @ 0x80042D7C (SLUS_009.24) [confirmed]
 * Read: forces *param_1=1 if 0, puts back into the DCB the function saved in 0x80069A60 and calls it with the
 * same arguments (this is the hook installed by Lib_FirstFilePatched).
 */
#include "common.h"

typedef struct DevEntry {
    char *name;
    u8 pad04[0x30];
    s32 (*hook)(s32 *, s32, s32);
    u8 pad38[0x18];
} DevEntry;

extern s32 strcmp(char *, char *);
extern s32 (*D_80069A60)(s32 *, s32, s32);
extern char D_80069A68[];

void Lib_FirstFileHook(s32 *arg0, s32 arg1, s32 arg2) {
    DevEntry *p;
    DevEntry *end;
    DevEntry *lim;
    s32 (*hook)(s32 *, s32, s32);

    if (*arg0 == 0) {
        *arg0 = 1;
    }
    p = *(DevEntry **)0x150;
    hook = D_80069A60;
    end = p + *(u32 *)0x154 / sizeof(DevEntry);
    if (p < end) {
        lim = end;
        do {
        if (p->name != NULL && strcmp(p->name, D_80069A68) == 0) {
            p->hook = hook;
            break;
        }
            p++;
        } while (p < lim);
    }
    D_80069A60(arg0, arg1, arg2);
}
