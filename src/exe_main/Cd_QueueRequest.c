#include "common.h"
/** Cd_QueueRequest @ 0x800401E0 (SLUS_009.24) [confirmed]
 * Read: clears state/errors, writes the priority in +0xB and queues the request (at the tail, or at the head if
 * priority) in a critical section. Same callers as Cd_AllocRequest.
 */

/* Queued CD drive request: fields at 0x4 (next), 0x8 (type), 0xB (mode) */
struct CdRequest {
    s32 pad0;
    struct CdRequest *next;  /* 0x4 */
    u8 type;                 /* 0x8 */
    u8 pad9;                 /* 0x9 */
    u8 padA;                 /* 0xA */
    u8 mode;                 /* 0xB */
};

struct CdHandler {
    u8 pad0[0xC];
    void (*run)(struct CdRequest *);  /* 0xC */
};

extern struct CdHandler *D_800699A0[];
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);

struct CdRequest *D_80056C48;   /* queue head */
void (*D_80056C4C)(void);       /* enqueue callback */
s32 D_80056C74;                 /* system flag */
struct CdRequest *D_80056C78;   /* queue tail */

void Cd_QueueRequest(struct CdRequest *req, s32 mode) {
    struct CdRequest *tail;
    struct CdRequest *oldHead;

    req->pad9 = 0;
    req->padA = 0;
    req->mode = mode;
    EnterCriticalSection();
    if (D_80056C48 == NULL) {
        ExitCriticalSection();
        req->next = NULL;
        D_80056C78 = req;
        D_80056C48 = req;
    } else {
        if (mode == 0) {
            tail = D_80056C78;
            req->next = NULL;
            D_80056C78 = req;
            tail->next = req;
            goto done;
        }
        if (D_80056C74 == 0) {
            ExitCriticalSection();
            oldHead = D_80056C48;
            D_80056C48 = req;
            req->next = oldHead;
        } else {
            req->next = D_80056C48->next;
            D_80056C48->next = req;
            if (req->next == NULL) {
                D_80056C78 = req;
            }
            D_80056C4C();
done:
            ExitCriticalSection();
        }
    }
    if (D_80056C74 == 0) {
        D_800699A0[req->type]->run(req);
    }
}
