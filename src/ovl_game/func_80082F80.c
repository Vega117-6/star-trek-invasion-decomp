/** Ship_GetSubobjectWorldPos @ 0x80082F80 (GAME.OVL) [confirmed]
 * Read: n-th element of the list (*ship)+0x9c (next +0x48), local copy +8..14, ApplyMatrixLV with ship matrix
 * +0x10c, adds ship pos +0x14; caller Ai_UpdateAttack.
 */
#include "common.h"

typedef struct { s32 w[4]; } Vec4W;
void ApplyMatrixLV(void *matrix, void *in, void *out);
void Vec3_AddInPlace(void *dst, void *src);

void Ship_GetSubobjectWorldPos(u8 *ship, u8 index, Vec4W *out) {
    u8 *node;

    node = *(u8 **)(*(u8 **)ship + 0x9C);
    while (index--) {
        node = *(u8 **)(node + 0x48);
    }
    *out = *(Vec4W *)(node + 8);
    ApplyMatrixLV(ship + 0x10C, out, out);
    Vec3_AddInPlace(out, ship + 0x14);
}
