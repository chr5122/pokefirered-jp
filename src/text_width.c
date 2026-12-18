#include "text.h"

/* JP Rev 0 glyph width lookup table has 6 entries (fonts 0..5) and takes only
 * a u16 glyphId (no US isJapanese flag). */
struct GlyphWidthFunc {
    u32 fontId;
    s32 (*func)(u16 glyphId);
};

extern const struct GlyphWidthFunc sGlyphWidthFuncs[6];

s32 (*GetFontWidthFunc(u8 glyphId))(u16 _glyphId)
{
    u32 i;

    for (i = 0; i < 6; ++i)
    {
        if (glyphId == sGlyphWidthFuncs[i].fontId)
            return *sGlyphWidthFuncs[i].func;
    }

    return NULL;
}
