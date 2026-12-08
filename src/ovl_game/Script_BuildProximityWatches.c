#include "common.h"
/** Script_BuildProximityWatches @ 0x800AD5C8 (GAME.OVL) [confirmed]
 * Scans triggers 0x8011c2a0 (0x30 bytes) with code 5 or 6 and counts them; if param_1!=0 fills an entry: A =
 * trigger node, B from condition 0x400, threshold from condition 0x80 (type 6, default -1) or 10 (type 5),
 * active=1. Returns the number of pairs; Game_Main with 0 (count) and Init.
 */

typedef struct { u8 type; u8 pad1[0x1B]; s32 handle[5]; } WatchSrc;
typedef struct { s32 node; s32 h0; s32 h1; u8 pad[2]; u8 f6; u8 f7; } WatchOut;
typedef struct { s32 flags; s32 arg; } Pair;
typedef struct { u8 pad[4]; Pair *pairs; u8 pad8[16]; } TypeDef;
extern u16 D_8011C298;
extern WatchSrc *D_8011C2A0;
extern TypeDef *D_80115FA4;
extern s32 Mission_FindTriggerNode(WatchSrc *e);
extern s32 Mission_FindNodeRecord(s32 node);
extern u16 Mission_CountPairList(Pair *p);
extern s32 Mission_ResolveHandleIfValid(s32 flags, s32 handle);

u16 Script_BuildProximityWatches(WatchOut *out) {
    u16 n;
    WatchSrc *e;
    u16 i;
    u8 ok;
    n = 0;
    e = D_8011C2A0;
    for (i = 0; i < D_8011C298; i++, e++) {
        ok = 0;
        if ((u8)(e->type - 5) < 2) {
            if (out != 0) {
                Pair *list;
                s32 *hp;
                u16 k, cnt;
                out->f6 = 1;
                out->f7 = e->type;
                out->node = Mission_FindNodeRecord(Mission_FindTriggerNode(e));
                { TypeDef *td = D_80115FA4; td += e->type; list = td->pairs; }
                ok = 1;
                hp = e->handle;
                cnt = Mission_CountPairList(list);
                out->h0 = 0;
                out->h1 = -1;
                for (k = 0; k < cnt; k++, list++, hp++) {
                    if (list->flags & 0x400) {
                        out->h0 = Mission_ResolveHandleIfValid(list->flags, *hp);
                    }
                    if ((list->flags & 0x80) && e->type == 6) {
                        out->h1 = Mission_ResolveHandleIfValid(list->flags, *hp);
                    }
                }
                do { if (e->type == 5) {
                    out->h1 = 10;
                } } while (0);
                out++;
            } else {
                ok = 1;
            }
            if (ok) {
                n++;
            }
        }
    }
    return n;
}
