#include "common.h"
/** Vram_AddPage @ 0x8003CCF8 (SLUS_009.24) [confirmed]
 * New free node 0x100x0x100 (x=y=0, +6 page) inserted before the sentinel in both lists (+0x10/+0x14 and
 * +0x18/+0x1C); the page's free counter = 1.
 */

typedef struct Page {
    u8 pad0[4];
    s16 unk4;
    s16 id;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    struct Page *next;
    struct Page *prev;
    struct Page *next2;
    struct Page *prev2;
} Page;
typedef struct {
    u8 a;
    u8 used;
} PageSlot;
void *Pool_Alloc(s32);
void *Pool_FromHandle(s32);
Page *D_80056C10;
Page *D_80056C14;
s32 D_80056C1C;
extern PageSlot D_80069748[];

void Vram_AddPage(s32 arg0) {
    Page *page;
    Page *handle;
    Page *prev;

    page = Pool_Alloc(2);
    page->unk4 = 0;
    page->id = arg0;
    page->unkA = 0;
    page->unk8 = 0;
    page->unkE = 0x100;
    page->unkC = 0x100;
    handle = Pool_FromHandle(D_80056C1C);
    page->next2 = handle;
    page->next = handle;
    prev = handle->prev;
    if (prev == NULL) {
        page->prev2 = NULL;
        page->prev = NULL;
        D_80056C14 = page;
        D_80056C10 = page;
    } else {
        prev->next = page;
        page->prev = prev;
        prev = handle->prev2;
        prev->next2 = page;
        page->prev2 = prev;
    }
    handle->prev2 = page;
    handle->prev = page;
    D_80069748[arg0].used = 1;
}
