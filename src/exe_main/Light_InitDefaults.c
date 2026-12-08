#include "common.h"
/** Light_InitDefaults @ 0x8002A3E4 (SLUS_009.24) [confirmed]
 * For the 3 lights calls Light_SetDirection(i, constant vector 0x80017E54) and zeroes 4 shorts (+0..+6) of the
 * 0x18-byte record at 0x8005C490+i*0x18. Called from Gfx_Init, Game_Main, Databank_SetFade, DualVessel_Open.
 */

typedef struct {
    s32 w[4];
} LightDir;

extern LightDir D_80017E54;
extern s32 Light_SetDirection(s32, LightDir *);
extern s16 D_8005C490;
extern s16 D_8005C492;
extern s16 D_8005C494;
extern s16 D_8005C496;

void Light_InitDefaults(void) {
    LightDir dir;
    s32 index;
    s32 off;

    dir = D_80017E54;
    index = 0;
    off = 0;
    do {
        Light_SetDirection(index, &dir);
        *(s16 *)((u8 *)&D_8005C496 + off) = 0;
        *(s16 *)((u8 *)&D_8005C490 + off) = 0;
        *(s16 *)((u8 *)&D_8005C492 + off) = 0;
        *(s16 *)((u8 *)&D_8005C494 + off) = 0;
        off += 0x18;
        index += 1;
    } while (index < 3);
}
