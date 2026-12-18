/* Japanese nickname and player-name fields use five bytes plus the terminator.
 * The two copy loops use different counter widths in revision 0. */
#include "jp_fields.h"
#define NAME_LIMIT 5

Byte *StringCopy_Nickname(Byte *dest, const Byte *src)
{
    Byte n;
    unsigned int limit = NAME_LIMIT;
    for (n = 0; n < limit; n++)
        if ((dest[n] = src[n]) == END)
            return &dest[n];
    dest[n] = END;
    return &dest[n];
}

Byte *StringGet_Nickname(Byte *name)
{
    Byte n;
    unsigned int limit = NAME_LIMIT;
    for (n = 0; n < limit; n++)
        if (name[n] == END)
            return &name[n];
    name[n] = END;
    return &name[n];
}

Byte *StringCopy_PlayerName(Byte *dest, const Byte *src)
{
    int n;
    int limit = NAME_LIMIT;
    for (n = 0; n < limit; n++)
        if ((dest[n] = src[n]) == END)
            return &dest[n];
    dest[n] = END;
    return &dest[n];
}
