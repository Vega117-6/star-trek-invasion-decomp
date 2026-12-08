#include "common.h"
/** Script_StepThread @ 0x8009D758 (GAME.OVL) [confirmed]
 * If +0xc !=0 waits until 80116148 (mission time) reaches it; if +0x94 >0 decrements it and at 0 with
 * +0x8c!=0xFF re-runs Script_FireTimer(Script_FindTimer(id),1); otherwise Script_Execute: return 0 = suspended
 * (saves stack/constants), !=0 = finished (pc=0, counter--).
 */

void *Script_FindTimer(s32);
void Script_FireTimer(void *, s32);
s32 Script_Execute(void *);
extern u32 D_80116148;
extern s32 D_8011D554;
extern s32 D_8011D558;
extern void *D_8011D578;
extern s8 D_8011D584;
extern u8 D_8011D594;

void Script_StepThread(void *arg0) {
    u32 waitTime;
    s32 timer;
    s32 timerId;
    s32 savedA;
    s32 savedB;
    s32 newA;
    s32 newB;
    u8 count;

    waitTime = *(u32 *)((u8 *)arg0 + 0xC);
    if (waitTime != 0) {
        if (waitTime >= D_80116148) {
            return;
        }
        *(u32 *)((u8 *)arg0 + 0xC) = 0;
    }
    timer = *(s32 *)((u8 *)arg0 + 0x94);
    if (timer != 0) {
        timer--;
        *(s32 *)((u8 *)arg0 + 0x94) = timer;
        if (timer <= 0) {
            timerId = *(u8 *)((u8 *)arg0 + 0x8C);
            *(s32 *)((u8 *)arg0 + 0x94) = 0;
            if (timerId != 0xFF) {
                *(u8 *)((u8 *)arg0 + 0x8C) = 0xFF;
                Script_FireTimer(Script_FindTimer(timerId), 1);
            }
        }
        return;
    }
    savedA = *(s32 *)arg0;
    savedB = *(s32 *)((u8 *)arg0 + 4);
    D_8011D584 = 0;
    D_8011D578 = arg0;
    D_8011D558 = savedA;
    D_8011D554 = savedB;
    if (Script_Execute(arg0) != 0) {
        count = D_8011D594;
        *(s32 *)((u8 *)arg0 + 0x10) = 0;
        D_8011D594 = count - 1;
        return;
    }
    newA = D_8011D558;
    newB = D_8011D554;
    *(s32 *)arg0 = newA;
    *(s32 *)((u8 *)arg0 + 4) = newB;
}
