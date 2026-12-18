#include "text.h"

struct KeypadIcon {
    u16 tileOffset;
    u8 width;
    u8 height;
};

extern const struct KeypadIcon sKeypadIcons[];
extern const u8 gKeypadIconTiles[];
extern const u16 sFontSmallJapaneseGlyphs[];
extern const u16 sFontTallJapaneseGlyphs[];
extern const u16 sFontNormalJapaneseGlyphs[];
extern const u8 sFontNormalJapaneseGlyphWidths[];
extern const u16 sFontMaleJapaneseGlyphs[];
extern const u8 sFontMaleJapaneseGlyphWidths[];
extern const u16 sFontFemaleJapaneseGlyphs[];
extern const u8 sFontFemaleJapaneseGlyphWidths[];
extern const u16 sFontBoldJapaneseGlyphs[];

void BlitBitmapRectToWindow(u8 windowId, const u8 *pixels, u16 srcX, u16 srcY, u16 srcWidth, int srcHeight, u16 destX, u16 destY, u16 rectWidth, u16 rectHeight);

u8 DrawKeypadIcon(u8 windowId, u8 keypadIconId, u16 x, u16 y)
{
    BlitBitmapRectToWindow(
        windowId,
        gKeypadIconTiles + (sKeypadIcons[keypadIconId].tileOffset * 0x20),
        0,
        0,
        0x80,
        0x80,
        x,
        y,
        sKeypadIcons[keypadIconId].width,
        sKeypadIcons[keypadIconId].height);
    return sKeypadIcons[keypadIconId].width;
}

u8 GetKeypadIconTileOffset(u8 keypadIconId)
{
    return sKeypadIcons[keypadIconId].tileOffset;
}

u8 GetKeypadIconWidth(u8 keypadIconId)
{
    return sKeypadIcons[keypadIconId].width;
}

u8 GetKeypadIconHeight(u8 keypadIconId)
{
    return sKeypadIcons[keypadIconId].height;
}

/* JP Rev 0 glyph decompressors and width getters operate directly on the
 * Japanese font tables (no US isJapanese flag parameter). */
void DecompressGlyph_Small(u16 glyphId)
{
    const u16 *glyphs;

    glyphs = sFontSmallJapaneseGlyphs + (0x100 * (glyphId >> 0x4)) + (0x8 * (glyphId & 0xF));
    DecompressGlyphTile(glyphs, (u16 *)gGlyphInfo.pixels);
    DecompressGlyphTile(glyphs + 0x80, (u16 *)(gGlyphInfo.pixels + 0x40));
    gGlyphInfo.width = 8;
    gGlyphInfo.height = 12;
}

s32 GetGlyphWidth_Small(u16 glyphId)
{
    return 8;
}

void DecompressGlyph_NormalCopy1(u16 glyphId)
{
    const u16 *glyphs;

    glyphs = sFontTallJapaneseGlyphs + (0x100 * (glyphId >> 0x4)) + (0x8 * (glyphId & 0xF));
    DecompressGlyphTile(glyphs, (u16 *)gGlyphInfo.pixels);
    DecompressGlyphTile(glyphs + 0x80, (u16 *)(gGlyphInfo.pixels + 0x40));
    gGlyphInfo.width = 8;
    gGlyphInfo.height = 16;
}

s32 GetGlyphWidth_NormalCopy1(u16 glyphId)
{
    return 8;
}

void DecompressGlyph_Normal(u16 glyphId)
{
    const u16 *glyphs;
    int i;
    u8 lastColor;

    if (glyphId == 0)
    {
        lastColor = GetLastTextColor(2);

        for (i = 0; i < 0x80; i++)
        {
            gGlyphInfo.pixels[i] = lastColor | lastColor << 4;
            gGlyphInfo.width = 10;
            gGlyphInfo.height = 12;
        }
    }
    else
    {
        glyphs = sFontNormalJapaneseGlyphs + (0x100 * (glyphId >> 0x3)) + (0x10 * (glyphId & 0x7));
        DecompressGlyphTile(glyphs, (u16 *)gGlyphInfo.pixels);
        DecompressGlyphTile(glyphs + 0x8, (u16 *)(gGlyphInfo.pixels + 0x20));
        DecompressGlyphTile(glyphs + 0x80, (u16 *)(gGlyphInfo.pixels + 0x40));
        DecompressGlyphTile(glyphs + 0x88, (u16 *)(gGlyphInfo.pixels + 0x60));
        gGlyphInfo.width = sFontNormalJapaneseGlyphWidths[glyphId];
        gGlyphInfo.height = 12;
    }
}

s32 GetGlyphWidth_Normal(u16 glyphId)
{
    if (glyphId == 0)
        return 10;

    return sFontNormalJapaneseGlyphWidths[glyphId];
}

void DecompressGlyph_NormalCopy2(u16 glyphId)
{
    const u16 *glyphs;
    int i;
    u8 lastColor;

    if (glyphId == 0)
    {
        lastColor = GetLastTextColor(2);

        for (i = 0; i < 0x80; i++)
        {
            gGlyphInfo.pixels[i] = lastColor | lastColor << 4;
            gGlyphInfo.width = 10;
            gGlyphInfo.height = 12;
        }
    }
    else
    {
        glyphs = sFontNormalJapaneseGlyphs + (0x100 * (glyphId >> 0x3)) + (0x10 * (glyphId & 0x7));
        DecompressGlyphTile(glyphs, (u16 *)gGlyphInfo.pixels);
        DecompressGlyphTile(glyphs + 0x8, (u16 *)(gGlyphInfo.pixels + 0x20));
        DecompressGlyphTile(glyphs + 0x80, (u16 *)(gGlyphInfo.pixels + 0x40));
        DecompressGlyphTile(glyphs + 0x88, (u16 *)(gGlyphInfo.pixels + 0x60));
        gGlyphInfo.width = 10;
        gGlyphInfo.height = 12;
    }
}

s32 GetGlyphWidth_NormalCopy2(u16 glyphId)
{
    return 10;
}

void DecompressGlyph_Male(u16 glyphId)
{
    const u16 *glyphs;
    int i;
    u8 lastColor;

    if (glyphId == 0)
    {
        lastColor = GetLastTextColor(2);

        for (i = 0; i < 0x80; i++)
        {
            gGlyphInfo.pixels[i] = lastColor | lastColor << 4;
            gGlyphInfo.width = 10;
            gGlyphInfo.height = 12;
        }
    }
    else
    {
        glyphs = sFontMaleJapaneseGlyphs + (0x100 * (glyphId >> 0x3)) + (0x10 * (glyphId & 0x7));
        DecompressGlyphTile(glyphs, (u16 *)gGlyphInfo.pixels);
        DecompressGlyphTile(glyphs + 0x8, (u16 *)(gGlyphInfo.pixels + 0x20));
        DecompressGlyphTile(glyphs + 0x80, (u16 *)(gGlyphInfo.pixels + 0x40));
        DecompressGlyphTile(glyphs + 0x88, (u16 *)(gGlyphInfo.pixels + 0x60));
        gGlyphInfo.width = sFontMaleJapaneseGlyphWidths[glyphId];
        gGlyphInfo.height = 12;
    }
}

s32 GetGlyphWidth_Male(u16 glyphId)
{
    if (glyphId == 0)
        return 10;

    return sFontMaleJapaneseGlyphWidths[glyphId];
}

void DecompressGlyph_Female(u16 glyphId)
{
    const u16 *glyphs;
    int i;
    u8 lastColor;

    if (glyphId == 0)
    {
        lastColor = GetLastTextColor(2);

        for (i = 0; i < 0x80; i++)
        {
            gGlyphInfo.pixels[i] = lastColor | lastColor << 4;
            gGlyphInfo.width = 10;
            gGlyphInfo.height = 12;
        }
    }
    else
    {
        glyphs = sFontFemaleJapaneseGlyphs + (0x100 * (glyphId >> 0x3)) + (0x10 * (glyphId & 0x7));
        DecompressGlyphTile(glyphs, (u16 *)gGlyphInfo.pixels);
        DecompressGlyphTile(glyphs + 0x8, (u16 *)(gGlyphInfo.pixels + 0x20));
        DecompressGlyphTile(glyphs + 0x80, (u16 *)(gGlyphInfo.pixels + 0x40));
        DecompressGlyphTile(glyphs + 0x88, (u16 *)(gGlyphInfo.pixels + 0x60));
        gGlyphInfo.width = sFontFemaleJapaneseGlyphWidths[glyphId];
        gGlyphInfo.height = 12;
    }
}

s32 GetGlyphWidth_Female(u16 glyphId)
{
    if (glyphId == 0)
        return 10;

    return sFontFemaleJapaneseGlyphWidths[glyphId];
}

void DecompressGlyph_Bold(u16 glyphId)
{
    const u16 *glyphs;

    glyphs = sFontBoldJapaneseGlyphs + (0x100 * (glyphId >> 0x4)) + (0x8 * (glyphId & 0xF));
    DecompressGlyphTile(glyphs, (u16 *)gGlyphInfo.pixels);
    DecompressGlyphTile(glyphs + 0x80, (u16 *)(gGlyphInfo.pixels + 0x40));
    gGlyphInfo.width = 8;
    gGlyphInfo.height = 12;
}
