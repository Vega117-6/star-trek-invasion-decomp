#include "common.h"
/** Trk_LoadColl @ 0x8002B460 (SLUS_009.24) [confirmed]
 * Handler of the COLL chunk (tag 0x4C4C4F43) called from Trk_Parse: allocates the 0x10-byte structure and fills
 * it with Trk_ParseColl. The destination depends on the slot flags (0x8005C9B0+0x800569EC*100): bit0 slot
 * (+0x1C), bit1/2 collision shared between meshes with the same id (+0x2C stride 0x30), otherwise part param_2
 * (+0x30 stride 0x3C).
 */

typedef struct CollRef {
    u8 pad0[0x22];
    s16 id;
    s16 key;
    u8 pad1[6];
    void *coll;
} CollRef;

typedef struct CollSub {
    u8 pad[0x30];
    void *coll;
    u8 pad1[8];
} CollSub;

typedef struct CollSlot {
    u32 flags;
    u8 pad[0xE];
    s16 count;
    CollSub *subs;
    CollRef *refs;
    void *whole;
    u8 pad2[0x44];
} CollSlot;

typedef struct CollHdr {
    u8 pad[0xA];
    s16 key;
} CollHdr;

extern CollSlot D_8005C9B0[];
s32 D_800569EC;
s32 D_80056B20;

extern void *Mem_Alloc(s32 size);
extern void Trk_ParseColl(void *coll, void *data);
extern void Trk_FreeColl(void *coll);

void Trk_LoadColl(void *data, s32 index) {
    u32 flags = D_8005C9B0[D_800569EC].flags;
    CollHdr *hdr;
    s32 unused[4];
    s32 i;
    s32 ka;
    s32 kc;
    s16 kb;
    s16 kd;
    s32 k;
    CollRef *refs;
    CollRef *r;

    if (flags & 1) {
        void *p = Mem_Alloc(0x10);
        D_8005C9B0[D_800569EC].whole = p;
        Trk_ParseColl(p, data);
    } else if (flags & 2 ? 1 : flags & 4) {
        if (D_80056B20 != 0) {
            if (index == 0) {
                for (i = 0; i < D_800569EC; i++) {
                    u32 f = D_8005C9B0[i].flags;
                    if (f & 2 ? 1 : f & 4) {
                        s32 j;
                        for (j = 0; j < D_8005C9B0[D_800569EC].count; j++) {
                            refs = &D_8005C9B0[D_800569EC].refs[j];
                            ka = refs->key;
                            kb = ka;
                            if (ka <= 0) kb = -ka;
                            for (k = 0; k < D_8005C9B0[i].count; k++) {
                                r = (CollRef *)(k * 0x30 + (s32)D_8005C9B0[i].refs);
                                flags = r->key;
                                kd = flags;
                                if ((s32)flags <= 0) kd = -flags;
                                if ((s16)kd == kb) {
                                    refs->coll = r->coll;
                                }
                            }
                        }
                    }
                }
            }
            {
                s32 found;
                hdr = Mem_Alloc(0x10);
                Trk_ParseColl(hdr, data);
                found = 1;
                refs = D_8005C9B0[D_800569EC].refs;

                for (i = 0; i < D_8005C9B0[D_800569EC].count; i++) {
                    if (refs->coll == 0 && refs->key == hdr->key) {
                        refs->coll = hdr;
                        found = 0;
                    }
                    refs++;
                }
                if (found != 0) {
                    Trk_FreeColl(hdr);
                }
            }
        } else {
            hdr = Mem_Alloc(0x10);
            Trk_ParseColl(hdr, data);
            refs = D_8005C9B0[D_800569EC].refs;

            for (i = 0; i < D_8005C9B0[D_800569EC].count; i++) {
                if (refs->coll == 0 && refs->id == index) {
                    refs->coll = hdr;
                }
                refs++;
            }
        }
    } else {
        void *p = Mem_Alloc(0x10);
        D_8005C9B0[D_800569EC].subs[index].coll = p;
        Trk_ParseColl(D_8005C9B0[D_800569EC].subs[index].coll, data);
    }
}
