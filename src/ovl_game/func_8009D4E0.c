/** Script_StartThread @ 0x8009D4E0 (GAME.OVL) [confirmed]
 * (bytecode, thread|0, -, +8 frames/arguments, trigger id +0x8f, flag): max 24 threads (8011d594+1<0x18); pc
 * +0x10 = p+2, end +4 = p+u16(p); clears +0xc/+0x94, timer id +0x8c=0xFF; with flag!=0 sets +0x8e|=4 and, if the
 * trigger id has type 0x100, |=6 and runs Script_StepThread immediately.
 */
#include "common.h"

typedef struct Thread {
    u8 pad0[4];
    u8 *end;
    s32 arg;
    s32 f0C;
    u8 *pc;
    u8 pad14[0x78];
    u8 f8C;
    u8 f8D;
    u8 f8E;
    u8 f8F;
    u8 pad90[4];
    s32 f94;
} Thread;
typedef struct Entry { u16 kind; u8 pad[0x2E]; } Entry;
extern u8 D_8011D594;
extern Entry *D_8011C2A0;
extern Thread *Script_AllocThread(void);
extern void Script_StepThread(Thread *t);

Thread *Script_StartThread(u8 *script, Thread *t, s32 unused, s32 arg, u8 prio, u8 flag) {
    if (D_8011D594 + 1 < 0x18) {
        if (script != 0) {
            if (t == 0) {
                t = Script_AllocThread();
            }
            t->pc = script + 2;
            t->arg = arg;
            t->end = (u8 *)script + *(u16 *)script;
            t->f8D = 0;
            t->f8E = 0;
            t->f8F = prio;
            t->f8C = 0xFF;
            t->f0C = 0;
            t->f94 = 0;
            D_8011D594++;
            if (flag) {
                t->f8E |= 4;
                { Entry *e = &D_8011C2A0[prio];
                if (e->kind == 0x100) {
                    t->f8E |= 6;
                    Script_StepThread(t);
                } }
            }
            return t;
        }
    }
    return 0;
}
