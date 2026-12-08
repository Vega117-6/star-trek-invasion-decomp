#include "common.h"
/** Menu_CycleItem @ 0x80078A00 (FRONTEND.OVL) [confirmed]
 * Given a list {count, id...} finds the current id and returns the id moved by +/-n with wrap-around; used by
 * all menus (e.g. Options list 0x80093908)
 */

s32 Menu_CycleItem(s16 *list, s16 cur, s32 step) {
    s16 *p;
    s32 n;

    p = list + 1;
    while (*p != cur) {
        p++;
    }
    n = (p - list) + step;
    if (n == 0) {
        n = list[0];
    } else if (list[0] < n) {
        n = 1;
    }
    return list[n];
}
