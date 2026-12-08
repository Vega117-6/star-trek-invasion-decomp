#include "common.h"
/** Gfx_BeginFrame @ 0x80029B68 (SLUS_009.24) [confirmed]
 * alternates the current buffer 0x8005C374, updates 0x8005C468/0x8005C46C, ClearOTagR of the buffer's OT (size
 * 0x8005C48C) and appends DR_MODE (SetDrawMode/GetTPage); a second one for the bottom viewport if 0x80058DCA==2.
 */

void SetDrawMode(s32 prim, s32 mode, s32 tpage, s32 clut, s32 flags);
s32 GetTPage(s32 a, s32 b, s32 c, s32 d);
void AddPrim(s32 ot, void *prim);
void ClearOTagR(s32 ot, s32 count);
typedef struct { u8 pad[0x70]; s32 ot; s32 prim; } DB;
extern s32 D_800569B0;
extern s16 D_80058DCA;
extern s32 D_8005C374[];
extern void *D_8005C468;
extern void *D_8005C46C;
extern s16 D_8005C48C;
s32 D_80056B18;
s32 D_80056B1C;

void Gfx_BeginFrame(void) {
    s32 count;
    s32 flip;
    u8 *buf;
    s32 var_s0;

    count = D_8005C48C;
    flip = D_8005C374[0] ^ 1;
    D_8005C374[0] = flip;
    buf = (u8 *)D_8005C374 + 4 + flip * 0x78;
    D_8005C468 = buf;
    D_8005C46C = buf + 0x5C;
    ClearOTagR(*(s32 *)(buf + 0x70), count);
    D_80056B1C = ((DB *)D_8005C468)->ot;
    var_s0 = D_80056B18 = ((DB *)D_8005C468)->prim & 0xFFFFFF;
    SetDrawMode(var_s0, 1, D_800569B0, GetTPage(0, 1, 0, 0) & 0xFFFF, 0);
    AddPrim(*(s32 *)((u8 *)D_8005C468 + 0x70) + 0x306C, (void *)var_s0);
    var_s0 += 0xC;
    if (D_80058DCA == 2) {
        SetDrawMode(var_s0, 1, D_800569B0, GetTPage(0, 1, 0, 0) & 0xFFFF, 0);
        AddPrim(*(s32 *)((u8 *)D_8005C468 + 0x70) + 0x60EC, (void *)var_s0);
        var_s0 += 0xC;
    }
    D_80056B18 = var_s0;
}
