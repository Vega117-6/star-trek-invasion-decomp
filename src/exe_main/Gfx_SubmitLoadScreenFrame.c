/** Gfx_SubmitLoadScreenFrame @ 0x80034348 (SLUS_009.24) [confirmed]
 * Adds a DR_MODE to the OT (0x306c in the buffer of 0x8005C468) and calls Gfx_SubmitFrame + Gfx_WaitPending
 * (0x8005C470/78). Only caller: LoadScreen_Start (twice, after Gfx_BeginFrame). The old name Scene was vague.
 */
#include "common.h"

typedef struct GfxCtx {
    u8 pad00[0x70];
    void *bufs;             /* 0x70: base of the table and of the primitives */
} GfxCtx;

extern u8 *D_80056B18;
extern s32 D_800569B0;
extern GfxCtx *D_8005C468;
extern s32 D_8005C46C;
extern s32 D_8005C470;
extern s32 D_8005C478;
extern s16 D_8005C48C;

extern s32 GetTPage(s32 a, s32 b, s32 c, s32 d);
extern void SetDrawMode(u8 *prim, s32 a1, s32 a2, s32 a3, s32 a4);
extern void AddPrim(s32 table, u8 *prim);
extern s32 Gfx_SubmitFrame(s32 a0, GfxCtx *ctx, s32 a2);
extern s32 Gfx_WaitPending();

void Gfx_SubmitLoadScreenFrame(void) {
    u8 *cursor;

    cursor = D_80056B18;
    SetDrawMode(cursor, 1, D_800569B0, GetTPage(0, 1, 0, 0) & 0xFFFF, 0);
    AddPrim((s32)D_8005C468->bufs + 0x306C, cursor);
    cursor += 0xC;
    D_80056B18 = cursor;
    D_8005C470 = Gfx_SubmitFrame(D_8005C46C, D_8005C468, ((s32 *)D_8005C468->bufs)[D_8005C48C - 1]);
    D_8005C478 = Gfx_WaitPending();
}
