#include "common.h"
/** Path_BuildAllSegments @ 0x80093094 (GAME.OVL) [confirmed]
 * Only caller Mission_PostLoadInit; allocates 8011c24a*0xf4 bytes in 80058cb4; for each node of 8011c250 (step
 * 0x44) calls Path_InitSegment and sets +0xf0 to the length from Path_ComputeLength 80093840.
 */

typedef struct PathSegment {
    u8 pad00[0xF0];
    s32 length;              /* 0xF0 */
} PathSegment;

void *Mem_Alloc(s32);
s32 Path_ComputeLength(void *);
void Path_InitSegment(void *, s32);
extern void *D_80058CB4;
extern u16 D_8011C24A;
extern s32 D_8011C250;

void Path_BuildAllSegments(void) {
    s32 index;
    s32 sourceOffset;
    PathSegment *segment;

    if (D_8011C24A != 0) {
        segment = Mem_Alloc(D_8011C24A * 0xF4);
        D_80058CB4 = segment;
        sourceOffset = D_8011C250;
        index = 0;
        if (D_8011C24A != 0) {
            do {
                Path_InitSegment(segment, sourceOffset);
                segment->length = Path_ComputeLength(segment);
                segment += 1;
                sourceOffset += 0x44;
            } while ((u32)((index += 1) & 0xFFFF) < (u16)D_8011C24A);
        }
    }
}
