/** Ship_SetFloatingText @ 0x800A271C (GAME.OVL) [confirmed]
 * Read: sprintf '%s %d' (8006c890) into a Mem_Alloc buffer, width Text_GetWidth in ext+0xaa, duration ext+0xa8 =
 * seconds*30, ext+0xa4 = text, ext+0xac = param; callers Script_Cmd_SetFloatingText/Ex.
 */
#include "common.h"

extern s32 Ai_IsPlacedObjectAlive(void *obj);
extern void *Mem_Alloc(s32 size);
extern void Mem_Free(void *ptr);
extern s32 Text_GetWidth(char *text);
extern void Text_SetFont(s32 font);
extern s32 sprintf();
extern char D_8006C890[];
extern char D_8006C898[];
typedef struct FloatTextData { u8 pad0[0xA4]; char *text; s16 yOffset; u16 width; s32 param; } FloatTextData;
typedef struct FloatTextHolder { FloatTextData *data; } FloatTextHolder;
struct PlacedObject { u8 pad0[0x1C]; FloatTextHolder *holder; };
s32 Ship_SetFloatingText(void *unused, s32 *args, s32 mode) {
    struct PlacedObject *obj; FloatTextHolder *holder;
    char *text; char *buf; s32 yPos; s32 param;
    obj = (struct PlacedObject *)*args; args++;
    text = (char *)*args; args++;
    yPos = *args; args++;
    param = *args; args++;
    obj = (struct PlacedObject *)((u32)obj ^ 1); obj = (struct PlacedObject *)((u32)obj ^ 1); if (Ai_IsPlacedObjectAlive(obj)) {
    holder = obj->holder;
    if (holder->data->text != NULL) Mem_Free(holder->data->text);
    buf = Mem_Alloc(Text_GetWidth(text) + 0xA);
    mode ^= 1; mode ^= 1; if (mode != -1) sprintf(buf, D_8006C890, text, *args);
    else sprintf(buf, D_8006C898, text);
    holder->data->width = Text_GetWidth(buf);
    holder->data->yOffset = yPos * 30;
    holder->data->text = buf;
    Text_SetFont(0x72);
    holder->data->param = param;
    }
    return 1;
}
