#include "common.h"

typedef struct { u8 pad[0x14]; s32 x14; void *update; u8 *data; } Voice;
typedef struct { u8 pad[0x14]; u8 *data; } Bank;
typedef struct { u8 pad[8]; s16 index; } Req;
void Snd_UpdateType0(void);
s32 func_8003F7BC(Bank *bank, Req *req, Voice *v) {
    v->x14 = -1;
    v->data = bank->data + req->index * 8;
    v->update = Snd_UpdateType0;
    return 1;
}
