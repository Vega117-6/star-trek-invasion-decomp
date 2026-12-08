#include "common.h"
/** Gfx_LoadFontAndVramImage @ 0x80033114 (SLUS_009.24) [confirmed]
 * Gfx_ClearVram(0,1); loads resource param_1 (font/sprite table) into 0x80056B68 and, if param_3 != 0, resource
 * param_2 into a 0x4B000-byte buffer loaded to VRAM with LoadImage at (0x200,0), width param_3 and height 0x100
 * (verified by the coordinator: the name 'FontAtlas' was partial).
 */

extern void DrawSync(s32 mode);
extern void Gfx_ClearVram(s32 a, s32 b);
extern void LoadImage(s16 *rect, void *data);
extern s32 Mem_AllocTop(s32 size);
extern void Mem_Free(void *p);
extern s32 Res_Load(s32 id, void *dst, s32 flag);
s32 D_80056B68;
extern u8 *D_80056B88;
extern s16 D_80058DF8[];

void Gfx_LoadFontAndVramImage(s32 arg0, s32 arg1, s32 arg2) {
    s16 rect[4];

    Gfx_ClearVram(0, 1);
    D_80056B68 = Res_Load(arg0, 0, 0);
    arg0 = Mem_AllocTop(0x4B000);
    if (arg2 != 0) {
        Res_Load(arg1, (void *)arg0, 0);
        rect[0] = 0x200;
        rect[1] = 0;
        rect[2] = arg2;
        rect[3] = 0x100;
        if (D_80058DF8[0] != 0) {
            *(s16 *)(D_80056B88 + 0x8E) = 1;
        }
        LoadImage(rect, (void *)arg0);
        DrawSync(0);
        if (D_80058DF8[0] != 0) {
            *(s16 *)(D_80056B88 + 0x8E) = 0;
        }
    }
    Mem_Free((void *)arg0);
}
