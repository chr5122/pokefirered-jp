/* Synthetic strings and volatile storage only. No input files. */
#include <assert.h>
#include <string.h>
#include "../src/name_fields.c"
#include "../src/placeholders.c"
#include "../src/expand.c"
#include "../src/dynamic_slots.c"

static Byte save1[RIVAL_NAME_OFFSET + 6];
struct SaveBlock2Options { Byte data[9]; };
static struct SaveBlock2Options save2;
Byte *gSaveBlock1Ptr = save1;
struct SaveBlock2Options *gSaveBlock2Ptr = &save2;
Byte gStringVar1[20] = {0xfd, 3, END};
Byte gStringVar2[20] = {42, END};
Byte gStringVar3[20] = {END};
Byte gStringUnknown[1] = {END};
const Byte sHonorificMale[] = {10, END}, sHonorificFemale[] = {11, END};
const Byte sRivalDefaultMale[] = {12, END}, sRivalDefaultFemale[] = {13, END};
const Byte sVersionName[] = {7, END}, sTeam1[] = {8, END}, sTeam2[] = {9, END};
const Byte sLeader1[] = {10, END}, sLeader2[] = {11, END};
const Byte sLegend1[] = {12, END}, sLegend2[] = {13, END}, sEmptyString[] = {END};
const Byte *sDynamicSlots[8];
const Byte *(*const sPlaceholderFunctions[14])(void) = {
    PlaceholderUnknown, PlaceholderPlayer, PlaceholderVar1, PlaceholderVar2,
    PlaceholderVar3, PlaceholderHonorific, PlaceholderRival, PlaceholderVersion,
    PlaceholderTeam1, PlaceholderTeam2, PlaceholderLeader1, PlaceholderLeader2,
    PlaceholderLegend1, PlaceholderLegend2
};

static void names(void)
{
    Byte longName[] = {0, 1, 2, 3, 4, 5, END};
    Byte shortName[] = {0, END};
    Byte out[8] = {0};
    out[6] = 99;
    assert(StringCopy_Nickname(out, longName) == out + 5);
    assert(memcmp(out, longName, 5) == 0 && out[5] == END && out[6] == 99);
    assert(StringCopy_PlayerName(out, shortName) == out + 1);
    assert(out[1] == END && out[2] == 2);
    assert(StringGet_Nickname(out) == out + 1);
    assert(StringGet_Nickname(longName) == longName + 5 && longName[5] == END);
    assert(StringFill(out, 3, 0) == out && out[0] == END);
    assert(StringCopyPadded(out, shortName, 4, 3) == out + 3);
    assert(out[1] == 4 && out[2] == 4 && out[3] == END);
    assert(StringCopyPadded(out, longName, 4, 2) == out + 5);
    assert(memcmp(out, longName, 6) == 0);
}

static void dialogue(void)
{
    const Byte input[] = {0xfd, 1, 0xfd, 2, 0xfd, 5, 0xfd, 6, 0xfd, 14, END};
    Byte out[16];
    Byte *rival = save1 + RIVAL_NAME_OFFSET;
    save2.data[0] = 23;
    save2.data[1] = END;
    rival[0] = END;
    for (int gender = 0; gender <= 1; ++gender) {
        const Byte expected[] = {23, 42, 10 + gender, 12 + gender, END};
        save2.data[PLAYER_GENDER_OFFSET] = gender;
        assert(StringExpandPlaceholders(out, input) == out + 4);
        assert(memcmp(out, expected, sizeof expected) == 0);
        assert(rival[0] == END);
    }
    rival[0] = 0;
    rival[1] = END;
    assert(GetExpandedPlaceholder(6) == rival);
    assert(GetExpandedPlaceholder(255) == sEmptyString);
    for (int i = 7; i <= 13; i++)
        assert(*GetExpandedPlaceholder(i) == i);

    /* The native FD expander copies only one argument for FC 10.
     * Keep this stage distinct from the renderer's control parsing. */
    for (int op = 1; op <= 24; ++op) {
        const Byte lengths[] = {0,1,1,1,3,1,1,0,1,0,1,2,1,1,1,0,1,1,1,1,1,0,0,0,0};
        Byte control[] = {0xfc, op, END, END, END, 0, 0, END};
        int pos = 2 + lengths[op];
        control[pos] = 0xfd;
        control[pos+1] = 3;
        control[pos+2] = END;
        assert(StringExpandPlaceholders(out, control) == out + pos + 1);
        assert(memcmp(out, control, pos) == 0 && out[pos] == 42 && out[pos+1] == END);
    }
}

static void dynamic(void)
{
    const Byte nested[] = {0xf7, 7, END};
    const Byte input[] = {0xf7, 0, 0xf7, 1, 0xf7, 7, END};
    const Byte expected[] = {0xf7, 7, 42, END};
    Byte out[12];
    DynamicPlaceholderTextUtil_Reset();
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(0, nested);
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(7, gStringVar2);
    DynamicPlaceholderTextUtil_SetPlaceholderPtr(8, nested);
    assert(DynamicPlaceholderTextUtil_GetPlaceholderPtr(7) == gStringVar2);
    assert(DynamicPlaceholderTextUtil_ExpandPlaceholders(out, input) == out + 3);
    assert(memcmp(out, expected, sizeof expected) == 0);
    DynamicPlaceholderTextUtil_Reset();
    assert(DynamicPlaceholderTextUtil_ExpandPlaceholders(out, input) == out);
    assert(out[0] == END);
    assert(StringExpandPlaceholders(out, input) == out + 6);
    assert(memcmp(out, input, sizeof input) == 0);
}

int main(void)
{
    names();
    dialogue();
    dynamic();
    return 0;
}
