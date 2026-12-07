/** Snd_UploadSamples @ 0x8003F458 (SLUS_009.24) [confirmed]
 * Read: for each resident sample allocates a node (Pool_Alloc(3)) and queues it in Snd_QueueTransfer. Called
 * from Snd_LoadBank.
 */
#include "common.h"

struct SndSampleRec {
    u16 targetOffset;
    u16 sourceOffset;
    u16 remaining;
    u16 pad06;
};
struct SndSampleHeader {
    u8 pad00[0x10];
    struct SndSampleRec recs[0];
};
struct SndStream {
    u8 pad00[8];
    s32 ram8;
    struct SndSampleHeader *header;
    struct SndSampleRec *end;
};
struct SndTransfer {
    u8 pad00[8];
    volatile u8 status;
    u8 kind;
    u16 size;
    u16 sourceOffset;
    u16 targetOffset;
    s32 ram10;
    s32 ram14;
    u8 pad18[4];
    s32 zero1C;
};
extern void *Pool_Alloc(s32 size);
extern void Snd_QueueTransfer(struct SndTransfer *xfer);

void Snd_UploadSamples(struct SndStream *stream) {
    struct SndSampleRec *rec;
    struct SndSampleRec *end;
    u16 size;
    struct SndTransfer *xfer;
    s32 ram;

    rec = stream->header->recs;
    end = stream->end;
    for (; rec != end; rec++) {
        do {
            xfer = Pool_Alloc(3);
            xfer->kind = 2;
            xfer->status = 0;
            xfer->zero1C = 0;
            xfer->sourceOffset = rec->sourceOffset;
            xfer->targetOffset = rec->targetOffset;
            ram = stream->ram8;
            xfer->ram14 = ram;
            xfer->ram10 = ram;
            if (rec->remaining > 0x200) {
                size = 0x200;
            } else size = rec->remaining;
            xfer->size = size;
            Snd_QueueTransfer(xfer);
            rec->sourceOffset += size;
            rec->targetOffset += size;
            rec->remaining -= size;
            while (xfer->status != 3) {
            }
        } while (rec->remaining != 0);
    }
}
