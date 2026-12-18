/* Exercise the reconstructed routines on synthetic data only. */
#include <assert.h>
#include "../src/string.c"

int main(void)
{
    Byte out[12] = {0};
    const Byte empty[] = {END};
    const Byte first[] = {0, 1, END, 77};
    const Byte second[] = {0, 2, END};

    assert(StringLength(first) == 2);
    assert(StringLength(empty) == 0);
    assert(StringCopy(out, first) == out + 2);
    assert(StringCompare(first, out) == 0);
    assert(StringAppend(out, second) == out + 4);
    assert(out[2] == 0 && out[3] == 2 && out[4] == END);
    assert(StringCompare(first, second) == -1);
    assert(StringCompareN(first, second, 1) == 0);
    assert(StringCompareN(first, second, 2) == -1);
    assert(StringCompareN(first, second, 0) == -1);
    assert(StringCopyN(out, first, 4) == out + 4);
    assert(out[2] == END && out[3] == 77);
    assert(StringAppendN(out, second, 1) == out + 3);
    assert(out[2] == 0 && out[3] == 77);
    return 0;
}
