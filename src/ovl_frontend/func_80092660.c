/** MemCardGetDirentry @ 0x80092660 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: lists files with firstfile/nextfile (0x80042BE0); string 'Access Denied. : system busy'
 */
#include "common.h"

/* libmcrd MemCardGetDirentry. Byte-identical only with a cc1 that uses naturally aligned spill slots
 * (alter_reg with align 0 instead of -1, like GCC 2.8): with the stock cc1, count and the copy end pointer
 * go into 8-byte slots and the frame grows by 8 (score 29, stack offsets only). */
typedef struct { s32 busy, result, step, channel; } Card;
typedef struct { s32 data[10]; } Dir;
extern Card D_800AFBC8;
extern s32 D_800AFBC4;
extern s32 D_800AFBD4, D_800AFC1C;
extern char D_80075D74[], D_80075EC4[];
void Lib_McrdAcceptEvent(void);
void Lib_McrdPushEvent(void (*)(void));
void Lib_McrdMakePath(s32, char *);
char *strcat(char *, const char *);
s32 printf(const char *, ...);
void Lib_McrdClearEvents(void);
s32 Lib_FirstFilePatched(char *, Dir *);
s32 nextfile(Dir *);
s32 Lib_McrdWaitHwEvent(void);
s32 Lib_McrdConvertResult(s32);
s32 MemCardCallback(s32);
s32 MemCardSync(s32, s32, s32 *);
s32 MemCardGetDirentry(s32 channel, char *name, Dir *output, s32 *count, s32 offset, s32 max) {
    char path[32];
    Dir entry;
    s32 result;
    s32 retry, index, copied, two;
    s32 found;
    Card *card = (Card *)((u32)&D_800AFBC8 >> 31 >> 1 | (u32)&D_800AFBC8);
    if (*(volatile s32 *)&card->busy) {
        printf(D_80075EC4);
        return -1;
    }
    two = 2;
    Lib_McrdMakePath(channel, path);
    strcat(path, name);
    /* the barrier raises the retry priority above card (s2 vs s3) */
    do { retry = 0; } while (0);
    index = 0;
    result = 0;
    D_800AFBC4 |= 1 << card->channel;
    copied = 0;
    if (offset + max > 0) {
        do {
            if (index == 0) {
                for (;;) {
                    Lib_McrdClearEvents();
                    found = Lib_FirstFilePatched(path, &entry);
                    if (found) break;
                    result = Lib_McrdConvertResult(Lib_McrdWaitHwEvent());
                    if (!result) break;
                    if (++retry >= 4) {
                        D_800AFC1C = MemCardCallback(0);
                        if (card->busy > 0) {
                            printf(D_80075D74);
                        } else {
                            card->busy = two;
                            card->result = 0;
                            card->step = 0;
                            D_800AFBD4 = channel;
                            Lib_McrdPushEvent(Lib_McrdAcceptEvent);
                        }
                        MemCardSync(0, 0, &result);
                        MemCardCallback(D_800AFC1C);
                        return result;
                    }
                }
            } else {
                found = nextfile(&entry);
            }
            if (!found) break;
            if (index >= offset && output) {
                output[copied] = entry;
                copied++;
            }
            index++;
        } while (index < offset + max);
    }
    if (count) *count = copied;
    return 0;
}
