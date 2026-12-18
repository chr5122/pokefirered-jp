/* JP native byte strings use FF as terminator. The fixed-size operations
 * copy exactly count bytes, even across a terminator. */
typedef unsigned char Byte;
#define END 0xff

Byte *StringCopy(Byte *out, const Byte *in)
{
    while (*in != END) {
        *out = *in;
        ++out;
        ++in;
    }
    *out = END;
    return out;
}

Byte *StringAppend(Byte *out, const Byte *suffix)
{
    while (*out != END)
        ++out;
    return StringCopy(out, suffix);
}

Byte *StringCopyN(Byte *out, const Byte *in, Byte count)
{
    unsigned short index;
    for (index = 0; index < count; ++index)
        out[index] = in[index];
    return out + count;
}

Byte *StringAppendN(Byte *out, const Byte *suffix, Byte count)
{
    while (*out != END)
        ++out;
    return StringCopyN(out, suffix, count);
}

unsigned short StringLength(const Byte *s)
{
    unsigned short length = 0;
    while (s[length] != END)
        ++length;
    return length;
}

int StringCompare(const Byte *a, const Byte *b)
{
    while (*a == *b) {
        if (*a == END)
            return 0;
        ++a;
        ++b;
    }
    return *a - *b;
}

/* The native routine checks the first byte even when count is zero.
 * Callers must supply a positive bound. */
int StringCompareN(const Byte *a, const Byte *b, unsigned int count)
{
    while (*a == *b) {
        if (*a == END)
            return 0;
        ++a;
        ++b;
        if (--count == 0)
            return 0;
    }
    return *a - *b;
}
