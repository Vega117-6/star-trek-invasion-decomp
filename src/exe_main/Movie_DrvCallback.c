#include "common.h"
/** Movie_DrvCallback @ 0x800424EC (SLUS_009.24) [confirmed]
 * Pointer to +0x10 of the MOVIE driver struct 0x8004FAC8: CdGetSector into 4 buffers of 0x2000, sector skip
 * according to table 0x8004FAE8 (cycle of 40), SetMode/ReadS on error, ends with state 2.
 */

typedef struct Ring {
    u8 pad[0xC];
    u8 pos;
} Ring;

typedef struct Stream {
    u8 pad0[4];
    volatile u16 total;
    u8 pad1[2];
    u16 cur;
    u16 cnt;
    u8 sector;
    u8 idx;
    u8 buf;
    u8 phase;
    u8 pad2[2];
    volatile u16 flags;
    u8 *data;
    Ring *ringA;
    Ring *ringB;
} Stream;

typedef struct Drv {
    u8 pad0[4];
    s32 f4;
    u8 pad1;
    volatile u8 state;
    u8 f0A;
    u8 pad2;
    u8 bcd[4];
    Stream *stream;
} Drv;

typedef struct Sys {
    u8 pad0[4];
    s32 mode;
    u8 pad1[0xC];
    Ring *ring;
} Sys;

extern s32 CdControl();
extern void CdControlB();
extern void CdDataCallback();
extern void CdGetSector();
extern void Cd_IncBcdPos();
extern void Cd_SetResult();
extern void Movie_DrvStart();
extern void Snd_SetCdVolume();
extern void Xa_SetCdMix();
extern void Movie_ReadStreamHeader();
extern u8 D_8004FAC9[];
extern u8 D_8004FAE8[];
extern volatile s32 D_80056C48;
extern volatile s32 D_80056C5C;
extern Stream *D_80056C6C;
extern volatile s32 D_80056C74;
extern volatile u8 D_80056C84[];
u16 D_80056C88;
extern Sys *D_800697A8;

s32 Movie_DrvCallback(Drv *drv, s32 ev, s32 arg2, s32 arg3) {
    u8 res[4];
    Stream *s;
    Ring *r;
    u8 idx0, idx1;
    s32 v;
    u8 cur;
    u8 *bcd;
    u16 n;
    u8 t84;
    u16 tot;

    if (ev == 1) {
        if (arg3 == 2) {
            s = drv->stream;
            drv->f0A = 0;
            D_80056C5C = 0;
            s->flags &= 0xFFFD;
            if (s->flags & 1) {
                tot = s->total;
                s->cur = tot;
                s->cnt = tot;
                s->flags &= 0xFFFE;
                goto done;
            }
            if (s->total == 0xFFFF) {
                D_80056C6C = s;
                CdDataCallback(Movie_ReadStreamHeader);
            }
            t84 = D_80056C84[s->buf];
            if ((s8)t84 == ev) {
                r = s->ringA;
                if ((D_800697A8->mode & 0xF) == 3) {
                    s->buf = (s->buf + 1) & 3;
                    if (r == D_800697A8->ring) {
                        r = s->ringB;
                    }
                } else {
                    r->pos = (r->pos + 1) & 3;
                    r = s->ringB;
                }
                r->pos = (r->pos + 1) & 3;
                s->phase = (s->phase + 1) & 3;
                s->cur++;
                D_80056C84[s->buf] = 0;
            }
            CdGetSector(s->data + (s->buf << 13) + (s->sector << 11), 0x200);
            bcd = drv->bcd;
            Cd_IncBcdPos(bcd);
            idx0 = s->idx;
            idx1 = idx0 + 1;
            s->idx = idx1;
            cur = D_8004FAE8[idx0];
            if (D_8004FAE8[idx1 & 0xFF] == 1) {
                Cd_IncBcdPos(bcd);
                s->idx++;
                if (s->idx == 0x28) {
                    s->idx = 0;
                }
            }
            v = cur & 0xFF;
            if (v == 2) {
                s->sector = (s->sector + 1) & 3;
                if (s->sector == 0) {
                    D_80056C84[s->buf] = (D_80056C84[s->buf] ^ 1) & 1;
                    n = s->cnt + 1;
                    s->cnt = n;
                    s->buf = (s->buf + 1) & 3;
                    if (n >= s->total) {
done:
                        drv->state = 2;
                        D_80056C48 = drv->f4;
                        return 1;
                    }
                }
            }
            return 0;
        }
    }
    if (ev == 2) {
        if (arg3 == 1) {
            D_80056C74 = 0;
            CdControlB(0xE, D_8004FAC9, 0);
            D_80056C74 = ev;
            if (CdControl(0x1B, 0, res) == 0) {
                Cd_SetResult(drv, res[0]);
                return 0;
            }
            Snd_SetCdVolume(D_80056C88);
            Xa_SetCdMix(0x7F);
            return 0;
        }
        if (arg3 == 3) {
            if ((drv->state & 7) == 4) {
                D_80056C74 = 0;
                return 0;
            }
            Movie_DrvStart(drv);
        }
    }
    return 0;
}
