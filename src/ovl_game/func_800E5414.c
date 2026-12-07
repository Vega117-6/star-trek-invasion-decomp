/** Beam_InitPool @ 0x800E5414 (GAME.OVL) [confirmed]
 * Mem_Alloc(0x26C0)=40*0xF8 in 8011E460, chains the nodes with links +0xF0/+0xF4 into free list 8011E468, zeroes
 * 8011E464/E46C/E510 and the 10 heads per type 8011E514..E538; called from Game_Main.
 */
#include "common.h"

typedef struct Beam { s32 first; u8 pad[0xE4]; s32 e8; s32 ec; struct Beam *prev; struct Beam *next; } Beam;
extern Beam *D_8011E460[];
extern s32 D_8011E464;
extern Beam *D_8011E468;
extern s32 D_8011E46C;
extern s32 D_8011E510;
extern void *Mem_Alloc(s32 size);
void Beam_InitPool(void) {
    Beam *prev = 0;
    Beam *p;
    Beam *end;
    s32 i;
    Beam *pool = Mem_Alloc(0x26C0);
    D_8011E460[0] = pool;
    D_8011E46C = 0;
    D_8011E464 = 0;
    D_8011E468 = pool;
    D_8011E510 = 0;
    for (i = 9; i >= 0; i--) {
        ((s32 *)D_8011E460)[0x2D + i] = 0;
    }
    p = D_8011E460[0];
    end = (Beam *)((u8 *)p + 0x25C8);
    for (; p < end; ) {
        p->prev = prev;
        p->ec = 0;
        p->e8 = 0;
        prev = p;
        p->first = 0;
        p++;
        prev->next = p;
    }
    p->ec = 0;
    p->e8 = 0;
    p->first = 0;
    p->prev = prev;
    p->next = 0;
}
