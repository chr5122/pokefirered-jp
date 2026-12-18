/* Native FD expansion is recursive. Arguments to FC controls are literal
 * bytes, even if their value normally denotes a placeholder or end marker. */
#include "jp_fields.h"

Byte *StringExpandPlaceholders(Byte *out, const Byte *in)
{
    Byte token;
    for (;;) {
        token = *in++;
        switch (token) {
        case 0xff:
            *out = 0xff;
            return out;
        case 0xfd:
            out = StringExpandPlaceholders(out, GetExpandedPlaceholder(*in++));
            break;
        case 0xfc:
            *out++ = token;
            token = *in++;
            *out++ = token;
            switch (token) {
            case 7:
            case 9:
            case 15:
            case 21:
            case 22:
            case 23:
            case 24:
                break;
            case 4:
                *out++ = *in++;
                /* fall through */
            case 11:
                *out++ = *in++;
                /* fall through */
            default:
                *out++ = *in++;
                break;
            }
            break;
        case 0xfa:
        case 0xfb:
        case 0xfe:
        default:
            *out++ = token;
            break;
        }
    }
}
