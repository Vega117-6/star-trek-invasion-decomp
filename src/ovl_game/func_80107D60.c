/** Borg_AlignToExitWaypoint @ 0x80107D60 (GAME.OVL) [confirmed]
 * Model_NodeToWorld on the BGTUEX object (+0x5C0) for the nodes obj+0x54 (position +0x14) and obj+0x58 (target
 * +0xAC), then Math_MatrixFromDirection into +0x10C toward the target; callers EscapeSequence and
 * EscapeBlastWave.
 */
#include "common.h"

void Model_NodeToWorld(s32, s32 *, s32, void *);
void Math_NormalizeVector(s32 *, s32 *);
void Math_MatrixFromDirection(void *, s32 *);

typedef struct {
    s32 w[4];
} Quad;

extern void *D_80117144;
extern Quad D_8006CF38;

void Borg_AlignToExitWaypoint(void *arg0) {
    Quad sp10;
    s32 sp20[3];
    void *node;
    void *self;

    node = D_80117144;
    self = arg0;
    sp10 = D_8006CF38;
    Model_NodeToWorld(*(s32 *)((u8 *)node + 0x5C0), sp10.w, *(s32 *)((u8 *)self + 0x54), (u8 *)self + 0x14);
    Model_NodeToWorld(*(s32 *)((u8 *)D_80117144 + 0x5C0), sp10.w, *(s32 *)((u8 *)self + 0x58), (u8 *)self + 0xAC);
    sp20[0] = *(s32 *)((u8 *)self + 0xAC) - *(s32 *)((u8 *)self + 0x14);
    sp20[1] = *(s32 *)((u8 *)self + 0xB0) - *(s32 *)((u8 *)self + 0x18);
    sp20[2] = *(s32 *)((u8 *)self + 0xB4) - *(s32 *)((u8 *)self + 0x1C);
    Math_NormalizeVector(sp20, sp20);
    Math_MatrixFromDirection((u8 *)self + 0x10C, sp20);
}
