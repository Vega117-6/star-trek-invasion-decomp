/** Borg_ComputePlayerProbePoints @ 0x800CEFC8 (GAME.OVL) [confirmed]
 * 14 local points from 80117144+0x3d4 rotated with the player matrix 80115ed4+0x10c, scaled 7000/4096 and added
 * to the position, written to 80117144+0x4b4 (stride 0x10); sole caller Borg_CollidePlayerShip.
 */
#include "common.h"

typedef struct PlayerShip {
    u8 pad0[0x14];
    s32 Base14;
    s32 Base18;
    s32 Base1C;
} PlayerShip;

extern u8 *D_80117144;
extern PlayerShip *g_PlayerShips;

void ApplyMatrixLV(void *Matrix, s32 *In, s32 *Out);

void Borg_ComputePlayerProbePoints(void) {
    s32 i;
    s32 *Point;
    s32 *Pos;
    s32 *Vel;
    PlayerShip *Ship;

    Point = (s32 *)(D_80117144 + 0x3D4);
    Pos = (s32 *)(D_80117144 + 0x4B4);
    for (i = 0; i < 14; i++) {
        ApplyMatrixLV((u8 *)g_PlayerShips + 0x10C, Point, Pos);
        Ship = g_PlayerShips;
        Pos[0] = Ship->Base14 + ((Pos[0] * 0x1B58) >> 12);
        Pos[1] = Ship->Base18 + ((Pos[1] * 0x1B58) >> 12);
        Pos[2] = Ship->Base1C + ((Pos[2] * 0x1B58) >> 12);
        Point += 4;
        Pos += 4;
    }
}
