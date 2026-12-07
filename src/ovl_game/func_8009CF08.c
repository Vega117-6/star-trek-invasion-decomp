/** Path_FindNextMarker @ 0x8009CF08 (GAME.OVL) [confirmed]
 * Searches among the PLACED OBJECTS (8011C310) for those whose ship type has category 6, with +0x21 == segment
 * index and +0x22 = fraction 0..0x1000: returns the first past the current fraction and in *param_4 the previous
 * one. In the 42 files no type has category 6: always returns 0, so no intermediate CameraReached.
 */
#include "common.h"

typedef struct ShipType {
    u8 pad0[0xA];
    s16 kind;
    u8 pad0C[0x44 - 0xC];
} ShipType;

typedef struct MarkerRec {
    u8 pad0[0x1A];
    u8 shipType;
    u8 pad1B[0x21 - 0x1B];
    u8 node;
    u16 value;
} MarkerRec;

s32 Path_GetNodeIndex(void *);
u8 Path_IsAttackPathRecord(void *);
extern u16 D_8011C30C;
extern MarkerRec *D_8011C310;
extern ShipType *g_ShipTypes;

u32 Path_FindNextMarker(void *node, u32 limit, u32 arg2, MarkerRec **out) {
    u32 best = 0;
    u32 bestBelow = 0;
    u16 count;
    s32 idx;
    MarkerRec *rec;
    u32 value;
    ShipType *td;

    if (Path_IsAttackPathRecord(node) == 0) {
        limit = (limit << 12) / arg2;
        if (node != 0) {
            idx = Path_GetNodeIndex(node);
            if (out != 0) {
                *out = 0;
            }
            rec = D_8011C310;
            for (count = 0; count < D_8011C30C; count++, rec++) {
                td = g_ShipTypes;
                td += rec->shipType;
                if (td->kind == 6 && rec->node == (u16)idx) {
                    value = rec->value;
                    if (limit < value) {
                        if (best != 0) {
                            if (value >= best) {
                                continue;
                            }
                        }
                        best = value;
                    } else if (out != 0) {
                        if (bestBelow < value) {
                            *out = rec;
                            bestBelow = rec->value;
                        }
                    }
                }
            }
        }
    }
    return best;
}
