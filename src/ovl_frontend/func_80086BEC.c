/** MemCard_AsciiToSjis @ 0x80086BEC (FRONTEND.OVL) [confirmed]
 * Converts an ASCII character to its Shift-JIS code (tables 0x80094F14/0x80094F20) for the save title; string
 * 'bad ASCII code 0x%x'
 */
#include "common.h"

extern s32 printf(const char *, ...);
extern char D_8007434C[];
extern u16 D_80094F20[];
extern u16 D_80094F14[];
extern u16 D_80094F16[];

u16 MemCard_AsciiToSjis(u8 c)
{
  u8 kind = 0;
  u8 table = 0;
  int new_var;
  u16 ret;
  if (((u8) (c - 0x20)) < 0x10)
  {
    table = 1;
  }
  else
    if (((u8) (c - 0x30)) < 0xA)
  {
  }
  else
    if (((u8) (c - 0x3A)) < 7)
  {
    table = 0xB;
  }
  else
    if (((u8) (c - 0x41)) < 0x1A)
  {
    kind = 1;
  }
  else
    if (((u8) (c - 0x5B)) < 6)
  {
    table = 0x25;
  }
  else
    if (((u8) (c - 0x61)) < 0x1A)
  {
    kind = 2;
  }
  else
    if (((u8) (c - 0x7B)) < 4)
  {
    table = 0x3F;
  }
  else
  {
    printf(D_8007434C, c);
    return 0;
  }
  if (table != 0)
  {
    ret = D_80094F20[c - (table + (new_var = 0x1F))];
  }
  else
  {
    ret = (D_80094F14[kind * 2] + c) - D_80094F16[kind * 2];
  }
  return ret;
}
