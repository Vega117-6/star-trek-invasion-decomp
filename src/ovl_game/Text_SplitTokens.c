#include "common.h"
/** Text_SplitTokens @ 0x800AED28 (GAME.OVL) [confirmed]
 * Skips tabs and spaces, stores in param_2 the pointer to each token and terminates it with NUL; returns the
 * number of tokens.
 */

extern char D_8006C8CC[];

s16 Text_SplitTokens(char *s, char **out)
{
    s16 n;
    u8 c;
    u8 d;
    s32 tab;
    s32 sp;

    n = 0;
    tab = 9;
    sp = ' ';
    do {
        while ((d = *s) == 9 || d == ' ') s++;
/*B*/
        if (*s == 0)
            break;
        *out++ = s;
        c = *s;
        n++;
        if (c == 9) goto cut;
        if (c == ' ') goto cut;
        tab = 9;
        sp = ' ';
    in:
        if (!c) goto cut;
        c = *++s;
        if (c == tab) goto cut;
        if (c != sp) goto in;
    cut:
/*D*/
        d = *s;
        *s = 0;
        s++;
    } while (d != 0);
    *out = D_8006C8CC;
    return n;
}
