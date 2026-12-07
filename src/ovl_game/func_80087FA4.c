/** Fx_AddWreckSeam @ 0x80087FA4 (GAME.OVL) [confirmed]
 * Verified: finds a free entry (state 5) among the 10 of pool 0x8011B438 (if full does nothing),
 * Fx_InitSeamCrawler on +4 (forward) and +0x28 (backward), allocates widths n*2 (memset 0) in +0x4C, colors n*4
 * (init 0x88DD) in +0x50, factors n*2 (init 0xFFF) in +0x54, state=0 and appends to the end of the list (head
 * obj+0x54, link seam+0x58); param_2/param_3 unused. Called by Ship_UpdateBreakApartController (80088ba8) on the
 * first iteration, once for each break line of table 0x8005CA10
 */
#include "common.h"

typedef struct Seam {
    s16 state;
    s16 pad2;
    u8 crawlA[0x24];
    u8 crawlB[0x24];
    s16 *heat;
    s32 *col;
    s16 *alpha;
    struct Seam *next;
} Seam;
typedef struct { u8 pad[0x54]; Seam *seams; } Wreck;
extern Seam D_8011B438[10];
void Fx_InitSeamCrawler(void *c, Wreck *w, s32 *path, s32 a, s32 b);
void *Mem_Alloc(s32);
void memset_80042F00(void *, s32, s32);

void Fx_AddWreckSeam(Wreck *w, s32 arg1, s32 arg2, s32 *path) {
    Seam *s;
    Seam *p;
    s32 i;

    s = NULL;
    for (i = 0; i < 10; i++) {
        if (D_8011B438[i].state == 5) {
            s = &D_8011B438[i];
            s->next = NULL;
            break;
        }
    }
    if (s == NULL) {
        return;
    }
    Fx_InitSeamCrawler(s->crawlA, w, path, 0, 0);
    Fx_InitSeamCrawler(s->crawlB, w, path, 0, 1);
    s->heat = Mem_Alloc(*path * 2);
    memset_80042F00(s->heat, 0, *path * 2);
    s->col = Mem_Alloc(*path * 4);
    for (i = 0; i < *path; i++) {
        s->col[i] = 0x88DD;
    }
    s->alpha = Mem_Alloc(*path * 2);
    for (i = 0; i < *path; i++) {
        s->alpha[i] = 0xFFF;
    }
    s->state = 0;
    if (w->seams == NULL) {
        w->seams = s;
        return;
    }
    for (p = w->seams; p->next != NULL; p = p->next);
    p->next = s;
}
