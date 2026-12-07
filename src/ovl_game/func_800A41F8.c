/** Script_PostButtonEvents @ 0x800A41F8 (GAME.OVL) [hot]
 * Reads new presses from *(0x80058C9C+8) and uses the masks of the scheme 0x8005BDE8..BDFE. Posts a single event
 * to the player's ship, determined by the last positive test. In MISS1 all events 0x34–0x3B were observed with
 * the original listener and scheme 0. Scheme 4 can produce 0x3B when 0x8005C2F2 is non-zero.
 */
#include "common.h"

typedef struct { u8 pad[8]; s32 buttons; } PadState;
extern PadState *D_80058C9C;
extern s16 D_8005BDA8[];
extern s16 D_8005BD2C;
extern u8 D_8005C2F2;
extern void **g_PlayerShips;
s32 Mission_PostShipEvent(void *, u8, s32, s32, s32);

void Script_PostButtonEvents(void) {
    s32 event;
    s16 *keys;
    s32 n;

    keys = D_8005BDA8;
    event = -1;
    if (D_80058C9C->buttons & D_8005BDA8[0x20]) {
        event = n = 0x34;
    }
    if (D_80058C9C->buttons & D_8005BDA8[0x21]) {
        event = 0x37;
    }
    if (D_80058C9C->buttons & D_8005BDA8[0x23]) {
        event = 0x36;
    }
    if (D_80058C9C->buttons & D_8005BDA8[0x22]) {
        event = 0x35;
    }
    if ((D_80058C9C->buttons & D_8005BDA8[0x28]) || (D_8005BD2C == 4 && D_8005C2F2 != 0)) {
        event = 0x3B;
    }
    if (D_80058C9C->buttons & keys[0x29]) {
        event = 0x39;
    }
    if (D_80058C9C->buttons & keys[0x2B]) {
        event = 0x3A;
    }
    if (D_80058C9C->buttons & keys[0x2A]) {
        event = 0x38;
    }
    n = event;
    if (n != -1) {
        Mission_PostShipEvent(*(void **)((u8 *)*g_PlayerShips + 0x50), n, 0, 0, 0);
    }
}
