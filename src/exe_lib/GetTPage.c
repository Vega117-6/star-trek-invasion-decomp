/** GetTPage @ 0x800105CC (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern int GetGraphType(void);
#define getTPage(tp,abr,x,y) ((((tp)&0x3)<<7)|(((abr)&0x3)<<5)|(((y)&0x100)>>4)|(((x)&0x3ff)>>6)|(((y)&0x200)<<2))
#define getTPageN(tp,abr,x,y) ((((tp)&0x3)<<9)|(((abr)&0x3)<<7)|(((y)&0x300)>>3)|(((x)&0x3ff)>>6))
unsigned short GetTPage(int tp, int abr, int x, int y)
{
    return (GetGraphType() == 1 || GetGraphType() == 2) ? getTPageN(tp, abr, x, y) : getTPage(tp, abr, x, y);
}
