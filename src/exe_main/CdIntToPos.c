/** CdIntToPos @ 0x8004489C (SLUS_009.24) [confirmed]
 * LBA+150 into minutes/seconds/sectors (75 sectors, 60 seconds) BCD
 */
#include "common.h"

typedef struct { u8 minute; u8 second; u8 sector; u8 track; } CdlLOC;
#define ENCODE_BCD(n) ((((n) / 10) << 4) + ((n) % 10))

CdlLOC *CdIntToPos(int i, CdlLOC *p)
{
    int min, sec, sector;
    i += 150;
    sec = i / 75;
    min = sec / 60;
    sector = i % 75;
    sec = sec % 60;
    p->sector = ENCODE_BCD(sector);
    p->second = ENCODE_BCD(sec);
    p->minute = ENCODE_BCD(min);
    return p;
}
