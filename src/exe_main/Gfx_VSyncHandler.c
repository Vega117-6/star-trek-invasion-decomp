/** Gfx_VSyncHandler @ 0x8003DCBC (SLUS_009.24) [confirmed]
 * Installed with VSyncCallback by Gfx_InitFrameQueue: Snd_ServiceStarts, increments the vsync counter
 * 0x80069794, calls the handler 0x80069788 and writes the SPU key-on bits accumulated in 0x800697EC/0x800697EE.
 */
#include "common.h"

extern void Snd_ServiceStarts(void);
extern void (*D_80069788[])(void *);
extern volatile s32 D_80069794;
extern s32 D_800697EC;
extern u16 D_800697EE;

void Gfx_VSyncHandler(void) {
    u16 video;
    void (**fp)(void *);

    D_800697EC = 0;
    Snd_ServiceStarts();
    fp = D_80069788;
    D_80069794++;
    fp[0](fp);
    video = (u16)D_800697EC;
    if (video != 0) {
        *(u16 *)0x1F801D88 = video;
    }
    if (D_800697EE != 0) {
        *(u16 *)0x1F801D8A = D_800697EE;
    }
}
