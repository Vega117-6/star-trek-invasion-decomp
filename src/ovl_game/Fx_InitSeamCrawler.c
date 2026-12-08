#include "common.h"
/** Fx_InitSeamCrawler @ 0x80085E18 (GAME.OVL) [confirmed]
 * Verified: fills a cursor of 0x24 bytes (18 shorts): pos [0..2] = vertex param_4, target [3..5] = next vertex
 * (param_5==0 forward with wrap to 0, otherwise backward with wrap to n-1), polyline pointer [6..7], ship
 * [8..9], [10]=Math_RandRange(10,0x28) (never read), [0xb]=current index, [0xc]=next, [0xd]=steps,
 * [0xe]=accumulated width, [0xf]=start index, [0x10]=direction; polyline: +0 count, +4 SVECTOR vertices of 8
 * bytes. Called twice (forward and backward) by Fx_AddWreckSeam on entry offsets +4 and +0x28
 */

typedef struct SeamEntry {
    u16 a;
    u16 b;
    u16 c;
    u16 pad;
} SeamEntry;

typedef struct SeamTable {
    s32 count;
    SeamEntry *entries;
} SeamTable;

typedef struct SeamCrawler {
    u16 startA;
    u16 startB;
    u16 startC;
    u16 curA;
    u16 curB;
    u16 curC;
    SeamTable *table;
    s32 arg1;
    s16 timer;
    s16 lastIndex;
    s16 curIndex;
    s16 phaseA;
    s16 phaseB;
    s16 index;
    s16 dir;
} SeamCrawler;

s16 Math_RandRange(s32, s32);

void Fx_InitSeamCrawler(SeamCrawler *crawler, s32 arg1, SeamTable *table, s32 index, s32 dir) {
    SeamEntry *entry;
    s16 next;
    u16 c;

    entry = table->entries + index;
    crawler->timer = Math_RandRange(10, 40);
    crawler->startA = entry->a;
    crawler->startB = entry->b;
    c = entry->c;
    crawler->dir = dir;
    crawler->phaseA = 0;
    crawler->phaseB = 0;
    crawler->index = index;
    crawler->lastIndex = index;
    crawler->startC = c;
    if (dir == 0) {
        next = index + 1;
        crawler->curIndex = next;
        if (next >= table->count) {
            crawler->curIndex = 0;
        }
    } else {
        next = index - 1;
        crawler->curIndex = next;
        if (next < 0) {
            crawler->curIndex = table->count - 1;
        }
    }
    entry = table->entries + crawler->curIndex;
    crawler->curA = entry->a;
    crawler->curB = entry->b;
    c = entry->c;
    crawler->table = table;
    crawler->arg1 = arg1;
    crawler->curC = c;
}
