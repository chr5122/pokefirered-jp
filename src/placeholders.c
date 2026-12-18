/* The original dispatch table contains 14 Thumb pointers. Preserve the
 * version-dependent strings by reference, including the paired slots. */
#include "jp_fields.h"

extern Byte *gSaveBlock1Ptr;
extern struct SaveBlock2Options *gSaveBlock2Ptr;
extern Byte gStringVar1[], gStringVar2[], gStringVar3[], gStringUnknown[];
extern const Byte sHonorificMale[], sHonorificFemale[];
extern const Byte sRivalDefaultMale[], sRivalDefaultFemale[];
extern const Byte sVersionName[], sTeam1[], sTeam2[], sLeader1[], sLeader2[];
extern const Byte sLegend1[], sLegend2[], sEmptyString[];
extern const Byte *(*const sPlaceholderFunctions[14])(void);

const Byte *PlaceholderUnknown(void) { return gStringUnknown; }
const Byte *PlaceholderPlayer(void) { return (const Byte *)gSaveBlock2Ptr; }
const Byte *PlaceholderVar1(void) { return gStringVar1; }
const Byte *PlaceholderVar2(void) { return gStringVar2; }
const Byte *PlaceholderVar3(void) { return gStringVar3; }

const Byte *PlaceholderHonorific(void)
{
    if (((const Byte *)gSaveBlock2Ptr)[PLAYER_GENDER_OFFSET] == 0)
        return sHonorificMale;
    return sHonorificFemale;
}

const Byte *PlaceholderRival(void)
{
    const Byte *saved = gSaveBlock1Ptr + RIVAL_NAME_OFFSET;
    if (saved[0] == END) {
        if (((const Byte *)gSaveBlock2Ptr)[PLAYER_GENDER_OFFSET] == 0)
            return sRivalDefaultMale;
        return sRivalDefaultFemale;
    }
    return saved;
}

const Byte *PlaceholderVersion(void) { return sVersionName; }
const Byte *PlaceholderTeam1(void) { return sTeam1; }
const Byte *PlaceholderTeam2(void) { return sTeam2; }
const Byte *PlaceholderLeader1(void) { return sLeader1; }
const Byte *PlaceholderLeader2(void) { return sLeader2; }
const Byte *PlaceholderLegend1(void) { return sLegend1; }
const Byte *PlaceholderLegend2(void) { return sLegend2; }

const Byte *GetExpandedPlaceholder(unsigned int id)
{
    if (id >= 14)
        return sEmptyString;
    return sPlaceholderFunctions[id]();
}

Byte *StringFill(Byte *out, Byte fill, unsigned short count)
{
    unsigned short i;
    for (i = 0; i < count; ++i)
        *out++ = fill;
    *out = END;
    return out;
}

Byte *StringCopyPadded(Byte *out, const Byte *in, Byte fill, unsigned short minimum)
{
    while (*in != END) {
        *out++ = *in++;
        if (minimum != 0)
            minimum--;
    }
    while (minimum--)
        *out++ = fill;
    *out = END;
    return out;
}
