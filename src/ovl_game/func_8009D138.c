#include "common.h"

s32 sprintf(char *, const char *, ...);
void Msg_Push(char *, s32, s32, s32, s32);
extern s16 D_80058DE4;
extern s16 D_80058DCE;
extern s16 D_8011C36C;
extern s16 g_TurretMode;
typedef struct {
    s16 state[32];
    s16 timer[32];
} TrainState;
extern TrainState *D_80058DC4;
extern char *D_8004F6F8[];
extern char D_8005BBE8[];
extern char D_8006C888[];

void func_8009D138(u8 *arg0) {
    s32 i;
    TrainState *s;

    if (D_80058DE4 == 2 || D_80058DCE != 0 || D_8011C36C != 0) {
        return;
    }
    i = 0;
    if (g_TurretMode != 0) {
        (*(void (**)(void))(arg0 + 0x4C))();
        return;
    }
    s = D_80058DC4;
    for (; i < 32; i++) {
        switch (s->state[i]) {
        case 1:
            if (--s->timer[i] <= 0) {
                sprintf(D_8005BBE8, D_8006C888, D_8004F6F8[i], D_8004F6F8[0x19C / 4]);
                Msg_Push(D_8005BBE8, 0x3C, 0, -1, 0);
                s->state[i] = 2;
                s->timer[i] = 0xF0;
            }
            break;
        case 2:
            if (--s->timer[i] <= 0) {
                sprintf(D_8005BBE8, D_8006C888, D_8004F6F8[i], D_8004F6F8[0x1A0 / 4]);
                Msg_Push(D_8005BBE8, 0x3C, 0, -1, 0);
                s->state[i] = 0;
            }
            break;
        }
    }
}
