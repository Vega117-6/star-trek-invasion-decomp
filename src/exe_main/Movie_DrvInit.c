/** Movie_DrvInit @ 0x80042984 (SLUS_009.24) [confirmed]
 * Pointer to +8 of the MOVIE driver struct 0x8004FAC8: SetLineF2 on the 8 border lines in 0x800699E0 (grey
 * 0x18), volume 0x80056C88 = 0x7FFF, clears request/active 0x80056C8C/0x80056C90.
 */
#include "common.h"

typedef struct MovieLine {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0, x1, y1;
} MovieLine;
extern void SetLineF2(MovieLine *);
extern MovieLine D_800699E0[];
extern void *D_80056C7C;
extern s32 func_80041E50;
s32 D_80056C80;
s16 D_80056C88;
s32 D_80056C8C;
s32 D_80056C90;
void Movie_DrvInit(void) {
    MovieLine *line;
    MovieLine *end;
    line = D_800699E0;
    end = line + 8;
    for (; line != end; line++) {
        SetLineF2(line);
        line->r = 0x18;
        line->g = 0x18;
        line->b = 0x18;
    }
    D_80056C88 = 0x7FFF;
    D_80056C80 = 0;
    D_80056C8C = 0;
    D_80056C90 = 0;
    D_80056C7C = &func_80041E50;
}
