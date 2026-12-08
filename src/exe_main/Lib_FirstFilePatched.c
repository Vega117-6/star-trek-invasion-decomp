#include "common.h"
/** Lib_FirstFilePatched @ 0x80042BE0 (SLUS_009.24) [confirmed]
 * Read the body: copies the device name up to ':' into 0x80069A68, searches the DCB table (0x150/0x154, entries
 * of 0x50), saves function +0x34 in 0x80069A60 and replaces it with Lib_FirstFileHook; then firstfile. Only
 * caller MemCardGetDirentry.
 */

struct DEVTAB { char *name; int pad[12]; void *firstfile; int pad2[6]; };
extern int D_80069A60;
extern char D_80069A68[];
extern int Lib_FirstFileHook();
extern int firstfile(signed char *, void *);
extern int strcmp(const char *, const char *);

int Lib_FirstFilePatched(signed char *name, void *dir)
{
    char *d;
    signed char *s = name;
    struct DEVTAB *p, *end;
    int found;
    struct DEVTAB *base; unsigned int cnt;

    d = D_80069A68;
    while (*s >= ';') {
        *d++ = *s++;
    }
    *d = 0;
    base = *(struct DEVTAB **)0x150;
    cnt = *(unsigned int *)0x154 / 80;
    for (p = base; p < base + cnt; p++) {
        if (p->name && strcmp(p->name, D_80069A68) == 0) {
            D_80069A60 = (int)p->firstfile;
            found = 1;
            goto out;
        }
    }
    found = 0;
out:
    if (!found) return 0;
    base = *(struct DEVTAB **)0x150;
    cnt = *(unsigned int *)0x154 / 80;
    for (p = base; p < base + cnt; p++) {
        if (p->name && strcmp(p->name, D_80069A68) == 0) {
            p->firstfile = Lib_FirstFileHook;
            break;
        }
    }
    return firstfile(name, dir);
}
