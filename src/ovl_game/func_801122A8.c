/** Carrier_FireBayBeam @ 0x801122A8 (GAME.OVL) [confirmed]
 * If the piece of the n-th hardpoint with type 9 bit has life > 0 (Ship_HasHardpointAmmo) gets its muzzle
 * (Ship_GetNthHardpointOfType) and world point (Ship_LocalToWorldScaled) and fires Beam_FireAtPoint(-1,0xFF),
 * returning the beam handle; called 4 times by Carrier_Update (state 9) with index 0..3.
 */
#include "common.h"

s32 Beam_FireAtPoint(s32, void *, void *, s32, s32, s32, s32);
void Ship_GetNthHardpointOfType(s32, s32, s32, void *, s32, s32);
s32 Ship_HasHardpointAmmo(s32, s32);
void Ship_LocalToWorldScaled(s32, void *, void *, s32);

s32 Carrier_FireBayBeam(s32 arg0, s32 arg1, s32 arg2)
{
  s32 sp20[4];
  s32 sp30[4];
  int new_var;
  s32 *w;
  s32 result;
  if (Ship_HasHardpointAmmo(arg0, 9) != 0)
  {
    if (arg0 || arg2)
    {
      Ship_GetNthHardpointOfType(arg0, arg1, 9, sp20, arg2, 1);
      w = sp30;
    }
    else
    {
      Ship_GetNthHardpointOfType(arg0, arg1, 9, sp20, arg2, 1);
    }
    if (1)
    {
      w = sp30;
      if (1)
      {
        Ship_LocalToWorldScaled(arg0, sp20, w, 1);
        result = Beam_FireAtPoint(arg0, sp20, w, -1, 0xFF, 0, 0);
      }
    }
  }
  else
  {
 do { } while (0);
    result = (new_var = 0);
  }
  return result;
}
