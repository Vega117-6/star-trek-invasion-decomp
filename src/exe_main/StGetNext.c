#include "common.h"
/** StGetNext @ 0x800476D0 (SLUS_009.24) [confirmed]
 * (addr*, header*): finds the ready slot (state 2), marks it 4 and returns data and header
 */

extern s32 D_80069B0C;
extern s32 D_80069B14;
extern s32 D_80069B20;
extern s32 D_80069B24;

s32 StGetNext(s32 *addr, u16 **header)
{
  u16 *p; s32 k;
  p = (u16 *) (D_80069B20 + (D_80069B0C << 5));
  if ((*p) == 1)
  {
    D_80069B0C = 0;
    if (D_80069B14 != 0)
    {
      *p = 0;
    }
    p = (u16 *) (D_80069B20 + (D_80069B0C << 5));
  }
  k = 2;
  if ((*(volatile u16 *)p) != k)
  {
    return 1;
  }
  *p = 4;
  *addr = (D_80069B20 + (D_80069B24 << 5)) + (D_80069B0C * 0x7E0);
  *header = p;
  return 0;
}
