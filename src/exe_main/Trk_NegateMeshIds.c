/** Trk_NegateMeshIds @ 0x8002D798 (SLUS_009.24) [confirmed]
 * For the mesh reference lists of the current slot (0x800569EC; entries of 0x30, pointer +0x28, entries of 0xC),
 * inverts the sign of short +0xE of the mesh pointed to. Only caller: Trk_Parse.
 */
#include "common.h"

typedef struct Vert { u8 pad0[0xE]; s16 v; } Vert;
typedef struct Node { s32 pad0; s32 pad4; Vert **vp; } Node;
typedef struct Mesh { s32 count; Node *nodes; } Mesh;
typedef struct Rec { s16 count; u8 pad[0x62]; } Rec;
typedef struct Rec2 { u8 *p; u8 pad[0x60]; } Rec2;
s32 D_800569EC;
extern Rec D_8005C9C2[];
extern Rec2 D_8005C9C8[];

void Trk_NegateMeshIds(void) {
    s32 i;
    s32 j;
    s32 off;
    Mesh *mesh;
    Node *cur;
    Vert *vert;    s32 t;

    for (i = 0; i < D_8005C9C2[D_800569EC].count; i++) {
        off = i * 0x30;
        mesh = *(Mesh **)(D_8005C9C8[D_800569EC].p + off + 0x28);
        cur = mesh->nodes;
        for (j = 0; j < mesh->count; j++, cur++) {
            vert = *cur->vp;
            t = vert->v; vert->v = -t;
        }
    }
}
