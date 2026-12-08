#include "common.h"
/** Gfx_DrawSyncHandler @ 0x8003DB50 (SLUS_009.24) [confirmed]
 * If bit 4 of 0x80069790 is set, uses the 4-bit command queue (word at +4 of 0x800697a8, nibble>>4): index 1..5
 * in jump table 0x800189a0 to DrawOTag/LoadImage. Called from WaitIdle and WaitPending.
 */

typedef struct { s32 pad0[3]; s32 rect; s32 *p; } ImgReq;
typedef struct {
    u8 pad0[4]; s32 rect[2]; u8 slot; u8 pad2[3]; void *ot2; void *chk; struct { u8 pad[0x14]; s32 base; } *buf;
} Slot;
typedef struct {
    u16 time; u16 pad;
    s32 cmds;
    u8 pad1[8];
    void *ot;
    Slot *slot;
    s32 *img;
} Queue;
extern volatile s32 D_80069790;
#define ADDR(T,G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
extern Queue *D_800697A8;
extern u8 D_80056C84[];
extern s32 LoadImage(void *rect, void *p);
extern void DrawOTag(void *ot);
extern s32 VSync(s32 mode);
void Gfx_DrawSyncHandler(void);

void Gfx_DrawSyncHandler(void) {
    Queue *q;
    s32 cmd;
    Slot *s;
    if (!(*ADDR(volatile s32, D_80069790) & 4)) return;
    q = D_800697A8;
    do {
        q->cmds >>= 4;
        cmd = q->cmds & 0xF;
    } while (cmd == 0);
    switch (cmd) {
    case 2:
        LoadImage((void *)q->img[0], (void *)q->img[1]);
        q->img = 0;
        break;
    case 1:
        DrawOTag(q->ot);
        break;
    case 3:
        s = q->slot;
        LoadImage(s->rect, (void *)(s->buf->base + (s->slot << 13)));
        break;
    case 4:
        D_80056C84[q->slot->slot] = 0;
        if (q->slot->chk != 0) {
            DrawOTag(q->slot->ot2);
        } else {
            Gfx_DrawSyncHandler();
        }
        q->slot = 0;
        break;
    case 5:
        D_80069790 ^= 6;
        q->time = VSync(1) - q->time;
        break;
    }
}
