#include "common.h"
/** Text_SetRevealSpeed @ 0x80085428 (FRONTEND.OVL) [confirmed]
 * Counts the characters of the string pointed to by 0x800AB2F4 and writes 0x80093DA4 =
 * (length/param)*0x10000/60; callers Screen_Briefing_Handler and Screen_Debrief_Handler
 */

extern s8 *D_800AB2F4;
extern s32 D_80093DA4;
void Text_SetRevealSpeed(s32 speed)
{
  s16 i;
  s32 count;
  s32 q, d;
  do { do { do { do { i = 0; } while (0); } while (0); } while (0); } while (0);
  count = 0;
 do { count++; } while (D_800AB2F4[i++] != 0);
  d = (u16)speed;
  do { do { q = count / d; D_80093DA4 = (q << 16) / 60; } while (0); } while (0);
}
