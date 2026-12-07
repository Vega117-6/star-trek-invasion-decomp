/** Cam_InitAll @ 0x8001F11C (SLUS_009.24) [confirmed]
 * Cam_Init(0) on the cameras 0x8005B538 and 0x8005B5E8, clears the saved-state flags 0x8005B470 and 0x8005B4CC;
 * called from Game_Main.
 */
#include "common.h"

extern u8 D_8005B538[];
extern s16 D_8005B470;
extern s16 D_8005B4CC;

void Cam_Init(s32 index, void *cam);

void Cam_InitAll(void) {
    Cam_Init(0, D_8005B538);
    Cam_Init(0, D_8005B538 + 0xB0);
    D_8005B470 = 0;
    D_8005B4CC = 0;
}
