/* Native JP dynamic strings use F7 + slot. As in the original, readers
 * require well-formed input (indices 0..7). Only the setter checks the id. */
#include "jp_fields.h"
extern const Byte *sDynamicSlots[8];

void DynamicPlaceholderTextUtil_Reset(void)
{
    int i;
    for (i = 0; i < 8; i++)
        sDynamicSlots[i] = 0;
}

void DynamicPlaceholderTextUtil_SetPlaceholderPtr(Byte id, const Byte *value)
{
    if (id < 8)
        sDynamicSlots[id] = value;
}

Byte *DynamicPlaceholderTextUtil_ExpandPlaceholders(Byte *out, const Byte *in)
{
    while (*in != 0xff) {
        if (*in != 0xf7) {
            *out++ = *in++;
        } else {
            const Byte *replacement;
            in++;
            replacement = sDynamicSlots[*in];
            if (replacement)
                out = StringCopy(out, replacement);
            in++;
        }
    }
    *out = 0xff;
    return out;
}

const Byte *DynamicPlaceholderTextUtil_GetPlaceholderPtr(Byte id)
{
    return sDynamicSlots[id];
}
