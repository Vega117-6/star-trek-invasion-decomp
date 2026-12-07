/** Text_DrawCentered @ 0x80032294 (SLUS_009.24) [confirmed]
 * x = short 0x8005C36A - Text_GetWidth(str)/2, then Text_Draw; returns the value of Text_Draw.
 */
#include "common.h"

s16 Text_Draw(s32, s16, s32);
s16 Text_GetWidth(s32);
extern u16 D_8005C36A;

s16 Text_DrawCentered(s32 str, s32 y) {
    return Text_Draw(str, D_8005C36A - (Text_GetWidth(str) >> 1), y);
}
