#include "common.h"
/** GsGetTimInfo @ 0x8004AB30 (SLUS_009.24) [guessed]
 * fills a GsIMAGE structure (pmode, px,py,pw,ph, pixel, cx,cy,cw,ch, clut) from a TIM; called by Tim_Upload
 */

typedef struct TimInfo {
    u32 flags;     /* 0x00 */
    u16 imageX;    /* 0x04 */
    u16 imageY;    /* 0x06 */
    u16 imageW;    /* 0x08 */
    u16 imageH;    /* 0x0A */
    u8 *imagePtr;  /* 0x0C */
    u16 clutX;     /* 0x10 */
    u16 clutY;     /* 0x12 */
    u16 clutW;     /* 0x14 */
    u16 clutH;     /* 0x16 */
    u8 *clutPtr;   /* 0x18 */
} TimInfo;

void GsGetTimInfo(u8 *p, TimInfo *info) {
    u8 *hdr;
    u32 flags;

    flags = *(u32 *)p;
    info->flags = flags;
    if ((flags >> 3) & 1) {
        p += 4;
        hdr = p + ((*(u32 *)p >> 2) << 2);
        p += 4;
        info->clutX = *(u16 *)(p + 0);
        info->clutY = *(u16 *)(p + 2);
        p += 4;
        info->clutW = *(u16 *)(p + 0);
        hdr += 4;
        info->clutH = *(u16 *)(p + 2);
        p += 4;
        info->clutPtr = p;
        info->imageX = *(u16 *)(hdr + 0);
        info->imageY = *(u16 *)(hdr + 2);
        hdr += 4;
        info->imageW = *(u16 *)(hdr + 0);
        info->imageH = *(u16 *)(hdr + 2);
        hdr += 4;
        info->imagePtr = hdr;
    } else {
        p += 8;
        info->imageX = *(u16 *)(p + 0);
        info->imageY = *(u16 *)(p + 2);
        p += 4;
        info->imageW = *(u16 *)(p + 0);
        info->imageH = *(u16 *)(p + 2);
        p += 4;
        info->imagePtr = p;
    }
}
