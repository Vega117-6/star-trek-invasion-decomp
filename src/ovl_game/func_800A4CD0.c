#include "common.h"
/** Script_Cmd_ReduceFxPools @ 0x800A4CD0 (GAME.OVL) [hot]
 * Before start (0x80059056=0) it reduces sparks, particles and light discs if their respective arguments are 0.
 * Reduces projectiles if the fourth argument is non-zero. Observed with the original scripts of MISS2 and MISS5,
 * with capacities 132/51/70/(170 or 102).
 */

extern s16 D_80059056;
extern s16 D_8005905A[];
extern s16 D_8005905E;
extern s16 D_80059060;
extern s16 D_80059062;

s32 Script_Cmd_ReduceFxPools(void *arg0, s32 *arg1) {
    s32 first;
    s32 second;
    s32 third;
    s32 fourth;

    if (D_80059056 == 0) {
        first = arg1[0];
        arg1++;
        second = arg1[0];
        arg1++;
        third = arg1[0];
        fourth = arg1[1];
        if ((first << 16) == 0) {
            D_8005905A[1] = 0x84;
        }
        if ((second << 16) == 0) {
            D_8005905E = 0x33;
        }
        if ((third << 16) == 0) {
            D_80059060 = 0x46;
        }
        if ((fourth << 16) != 0) {
            D_80059062 = 0x66;
        }
    }
    return 1;
}
