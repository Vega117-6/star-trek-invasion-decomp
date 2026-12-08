#include "common.h"
/** Text_CmdLsStr @ 0x800AEE74 (GAME.OVL) [confirmed]
 * Entry 73 of the keyword table 0x80116a0c, next to the string 'ls_str' (0x8006c8bc): concatenates the arguments
 * into text slot 0x8011d938 + n*0x30 (maximum 5, counter 0x80058e10).
 */

extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern s16 D_80058E10[];
extern char D_8006C8D0[];
extern char D_8011D938[][0x30];
void Text_CmdLsStr(char **args, s32 n) {
    s32 i;
    if (D_80058E10[0] < 5) {
        strcpy(D_8011D938[D_80058E10[0]], args[1]);
        for (i = 2; i < n; i++) {
            strcat(D_8011D938[D_80058E10[0]], D_8006C8D0);
            strcat(D_8011D938[D_80058E10[0]], args[i]);
        }
        D_80058E10[0]++;
    }
}
