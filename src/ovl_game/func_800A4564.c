/** Script_Cmd_ShowProgressCounter @ 0x800A4564 (GAME.OVL) [confirmed]
 * Cmd: 4 args (total, x, y, mode): closes the counter 0x8005903c and, if total!=0, starts
 * Hud_StartProgressCounter which draws 'current/total' (Hud_DrawProgressCounter 0x80092d68); mode 1 reads global
 * variable 0 (0x8011c294+4), 0 reads the counter 0x80059040. 16 uses in MISS1 with x=440 y=18.
 */
#include "common.h"

typedef struct ProgObj {
    u8 pad[0x4C];
    void (*fn)(struct ProgObj *);
} ProgObj;
extern u8 D_80058E1A[];
#define G_PROG (*(ProgObj **)(D_80058E1A + 0x222))
void Hud_StartProgressCounter(s32, s32, s32, s32);

extern ProgObj *D_8005903C;
#define G_PROG_V D_8005903C
s32 Script_Cmd_ShowProgressCounter(void *ctx, s32 *args) {
    ProgObj **pp;
    s32 id, b, c, d;

    id = *args;
    args++;
    b = *args;
    args++;
    c = args[0];
    d = args[1];
    pp = &G_PROG;
    if (*pp != 0) {
        G_PROG_V->fn(*pp);
        *pp = 0;
    }
    if (id != 0) {
        Hud_StartProgressCounter(id, b, c, d);
    }
    return 1;
}
