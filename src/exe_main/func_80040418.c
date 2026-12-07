#include "common.h"

typedef struct CdJob {
    u8 pad0[8];
    u8 type;
    volatile u8 flags;
} CdJob;

typedef struct CdHandler {
    u8 pad0[0x10];
    s32 (*run)(CdJob *, s32, u8 *, s32);
    u8 pad1[8];
    s32 (*result)(s32, u8);
} CdHandler;

s32 CdControl(s32, s32, s32);
s32 Cd_DispatchCallback(CdJob *, u8);
s32 Cd_SetResult(CdJob *, u8);
s32 Cd_StartNext(void);

s32 D_80056C40;
CdJob *D_80056C48;
volatile s32 D_80056C74;
extern CdHandler *D_800699A0[];

void func_80040418(s32 arg0, u8 *arg1) {
    CdJob *job;
    s32 type;
    s32 var_v0;

    if (D_80056C40 != D_80056C74) {
        job = D_80056C48;
        type = arg0 & 0xFF;
        if (job == NULL) {
            D_80056C40 = 0;
            D_80056C74 = 0;
            return;
        }
        if (type == 5) {
            if (D_800699A0[job->type]->result(D_80056C74, *arg1) == 1) {
                Cd_SetResult(job, *arg1);
            }
        } else if (!(job->flags & 8)) {
            if (job->flags & 0x10) {
                Cd_DispatchCallback(job, *arg1);
                var_v0 = (D_80056C74 != 3) ? (D_80056C74 = 3, CdControl(9, 0, 0)) : 0;
                if (var_v0 == 0) {
                    D_80056C74 = 0;
                    job->flags = 3;
                }
            } else if (D_800699A0[job->type]->run(job, type, arg1, D_80056C74) != 0) {
                goto block_13;
            }
        } else {
block_13:
            Cd_StartNext();
        }
    }
}
