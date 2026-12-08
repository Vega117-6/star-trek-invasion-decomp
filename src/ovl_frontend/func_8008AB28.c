#include "common.h"
/** StarMap_BuildSphere @ 0x8008AB28 (FRONTEND.OVL) [confirmed]
 * Computes with rcos/rsin a 33x32 spherical grid of SVECTOR in 0x800ABF58 and loads the UVs from the param
 * resource (0x8002E808 into 0x800AE070)
 */

extern s16 D_800ABF58;
extern s16 D_800ABF5A;
extern s16 D_800ABF5C;
extern u8 D_800AE070;

s32 rcos(s32);
s32 rsin(s32);
void *Res_Load(s32, s32, s32);
void Nebula_LoadColors(void *, u8 *);
void Mem_Free(void *);

void StarMap_BuildSphere(s32 arg0) {
    s32 lat;
    s32 lon;
    s32 row;
    s32 col;
    s32 offset;
    s32 cosLat;
    s32 cosLat2;
    s32 cosLon;
    s32 sinLon;
    void *data;

    lat = -0x400;
    for (row = 0; row < 0x21; row++, lat += 0x40) {
        lon = 0;
        for (col = 0; col < 0x20; col++, lon += 0x80) {
            cosLat = rcos(lat);
            sinLon = rsin(lon);
            offset = (col * 8) + (row << 8);
            *(s16 *)((u8 *)&D_800ABF58 + offset) = (s16)((((cosLat * 0xFFF) >> 12) * sinLon) >> 12);
            *(s16 *)((u8 *)&D_800ABF5A + offset) = (s16)((rsin(lat) * 0xFFF) >> 12);
            cosLat2 = rcos(lat);
            cosLon = rcos(lon);
            *(s16 *)((u8 *)&D_800ABF5C + offset) = (s16)((((cosLat2 * 0xFFF) >> 12) * cosLon) >> 12);
        }
    }
    data = Res_Load(arg0, 0, 0);
    Nebula_LoadColors(data, &D_800AE070);
    Mem_Free(data);
}
