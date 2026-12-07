/** Snd_StreamOnSector @ 0x80040B44 (SLUS_009.24) [confirmed]
 * Read: CdGetSector of 0x200 words into the circular buffer from 0x8000, queues blocks (max 0x180) with
 * Snd_QueueTransferNoLock to the SPU, frees the request at the end of the bank. Uses Cd_IncBcdPos and
 * Cd_ReadDrvStart.
 */
#include "common.h"

typedef struct SndNode {
    u8 pad0[4];
    struct SndNode *next;
    u8 pad8[8];
    u16 start;
    u16 length;
} SndNode;

typedef struct SndXfer {
    u8 pad0[8];
    u8 flag8;
    u8 flag9;
    u16 size;
    u8 padC[2];
    u16 pos;
    s32 offset;
    u32 pad14;
    SndNode *node;
    void (*done)(void);
} SndXfer;

typedef struct SndStream {
    u8 pad0[4];
    u8 *buffer;
    u8 pad8[0xA];
    u16 readPos;
    u16 writePos;
    u16 remaining;
    SndNode *node;
    SndXfer *xfer;
} SndStream;

typedef struct CdRequest {
    u8 pad0[0xC];
    u8 bcd[4];
    SndStream *stream;
} CdRequest;

extern s32 D_80056C48;
extern void Snd_MarkSamplesLoaded(void);
void CdGetSector(void *, s32);
s32 Cd_FreeRequest(CdRequest *);
void Cd_IncBcdPos(void *);
void Cd_ReadDrvStart(CdRequest *);
SndXfer *Pool_AllocNoLock(s32);
void Snd_QueueTransferNoLock(SndXfer *);

s32 Snd_StreamOnSector(CdRequest *req) {
    SndStream *st;
    SndXfer *xfer;
    u16 start;
    s32 offset;
    s32 n;
    s32 w;

    st = req->stream;
    if (st->readPos == st->writePos) {
        xfer = st->xfer;
        if (st->node->next == 0 && st->remaining == 0) {
            xfer->offset = (s32)st->buffer + (xfer->offset << 6);
            Snd_QueueTransferNoLock(xfer);
            D_80056C48 = Cd_FreeRequest(req);
            return 1;
        }
        st->xfer = Pool_AllocNoLock(3);
        if (st->xfer == 0) {
            st->xfer = xfer;
            Cd_ReadDrvStart(req);
            return 0;
        }
        if (st->remaining == 0) {
            st->node = st->node->next;
            st->remaining = st->node->length;
            start = st->node->start;
        } else {
            start = xfer->pos + xfer->size;
        }
        n = 0x200;
        offset = xfer->offset + xfer->size;
        if (offset == n) {
            offset = w = 0;
            n = 0x200;
        }
        xfer->offset = (s32)st->buffer + (xfer->offset << 6);
        Snd_QueueTransferNoLock(xfer);
        xfer = st->xfer;
        xfer->flag9 = 1;
        xfer->flag8 = 0;
        xfer->pos = start;
        xfer->offset = offset;
        xfer->size = n - offset;
        if (st->remaining < (u16)(n - offset)) {
            xfer->size = st->remaining;
        }
        if (xfer->size > 0x180) {
            xfer->size = 0x180;
        }
        st->remaining = st->remaining - xfer->size;
        if (st->remaining == 0) {
            xfer->done = Snd_MarkSamplesLoaded;
            xfer->node = st->node;
        } else {
            xfer->done = 0;
        }
        w = (xfer->size + offset + 0x1F) & ~0x1F;
        st->writePos = w;
        if (st->writePos == 0x200) {
            st->writePos = 0;
        }
    }
    CdGetSector(st->buffer + (st->readPos << 6), 0x200);
    Cd_IncBcdPos(req->bcd);
    st->readPos += 0x20;
    if (st->readPos == 0x200) {
        st->readPos = 0;
    }
    return 0;
}
