/** Text_WordWrap @ 0x80085A70 (FRONTEND.OVL) [confirmed]
 * Reformats param_1 into param_2 breaking lines when the line exceeds 0x16C pixels (0x123 if a medal is shown),
 * using Text_ReadWord/AppendString/CopyWhitespace
 */
#include "common.h"

s32 Text_ReadWord(s8 **, s8 *);
s32 Text_GetWidth(s8 *);
void Text_CopyWhitespace(s8 **, s8 **, s32 *);
void Text_AppendString(s8 **, s8 *);
extern s32 D_800AAA8C;

void Text_WordWrap(s8 *src, s8 *dst) {
    s8 word[0x3E8];
    s32 lineWidth;
    s32 wordWidth;
    s32 maxWidth;
    s8 *d;
    s8 nl;

    maxWidth = 0x16C;
    if (D_800AAA8C != 0) {
        maxWidth = 0x123;
    }
    lineWidth = 0;
    if (*src != 0) {
        do {
            Text_CopyWhitespace(&src, &dst, &lineWidth);
            if (Text_ReadWord(&src, word) != 0) {
                wordWidth = Text_GetWidth(word);
                if (maxWidth >= lineWidth + wordWidth) {
                    Text_AppendString(&dst, word);
                } else {
                    lineWidth = 0;
                    d = dst; dst = d + 1; *d = 0xA;
                    Text_AppendString(&dst, word);
                }
                lineWidth += wordWidth;
            }
            Text_CopyWhitespace(&src, &dst, &lineWidth);
        } while (*src != 0);
    }
    d = dst; dst = d + 1; *d = 0;
}
