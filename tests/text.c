/* Exercise the reconstructed text printer routines on synthetic data only. */
#include <assert.h>
#include "../src/text.h"

const struct FontInfo *fontTable;
struct TextPrinter sTempTextPrinter;
struct TextPrinter sTextPrinters[NUM_TEXT_PRINTERS];
struct Window gWindows[32];
struct GlyphInfo gGlyphInfo;
u16 sFontHalfRowLookupTable[0x51];
u16 sLastTextBgColor;
u16 sLastTextFgColor;
u16 sLastTextShadowColor;
const u8 sFontHalfRowOffsets[0x100] = {[1] = 0x50};
TextFlags gTextFlags;

void CopyWindowToVram(u8 windowId, u8 mode)
{
    (void)windowId;
    (void)mode;
}

#include "../src/text_printer.c"

int main(void)
{
    u8 fg = 0, bg = 0, shadow = 0;

    sTextPrinters[0].active = TRUE;
    sTextPrinters[31].active = TRUE;
    assert(IsTextPrinterActive(0) == TRUE);
    assert(IsTextPrinterActive(31) == TRUE);
    DeactivateAllTextPrinters();
    assert(IsTextPrinterActive(0) == FALSE);
    assert(IsTextPrinterActive(31) == FALSE);

    GenerateFontHalfRowLookupTable(2, 1, 3);
    assert(GetLastTextColor(0) == 2);
    assert(GetLastTextColor(2) == 1);
    assert(GetLastTextColor(1) == 3);
    assert(GetLastTextColor(9) == 0);
    /* Index 0 is all bgColor (1), index 80 (0x50) is all shadowColor (3). */
    assert(sFontHalfRowLookupTable[0] == 0x1111);
    assert(sFontHalfRowLookupTable[0x50] == 0x3333);

    /* Alternate high and low byte indices. Exercise both halves of a tile. */
    {
        u16 src[8] = {0x0100, 0x0001};
        u16 dst[16];
        DecompressGlyphTile(src, dst);
        assert(dst[0] == 0x3333 && dst[1] == 0x1111);
        assert(dst[2] == 0x1111 && dst[3] == 0x3333);
        assert(dst[15] == 0x1111);
    }

    /* Draw through the bottom edge of a tile, preserving adjacent pixels. */
    {
        struct TextPrinter tp = {0};
        u8 buffer[64] = {0};
        gWindows[0].tileData = buffer;
        gWindows[0].window.width = 1;
        gWindows[0].window.height = 2;
        tp.printerTemplate.currentY = 7;
        tp.printerTemplate.currentX = 7;
        gGlyphInfo.width = gGlyphInfo.height = 2;
        gGlyphInfo.pixels[0] = 0x12;
        gGlyphInfo.pixels[4] = 0x34;
        buffer[31] = 0xf5;
        CopyGlyphToWindow(&tp);
        assert(buffer[31] == 0x25 && buffer[35] == 0x40);
        assert(buffer[32] == 0 && buffer[36] == 0);
        gWindows[0].tileData = NULL;
    }

    SaveTextColors(&fg, &bg, &shadow);
    assert(fg == 2 && bg == 1 && shadow == 3);

    GenerateFontHalfRowLookupTable(5, 6, 7);
    assert(GetLastTextColor(0) == 5);
    RestoreTextColors(&fg, &bg, &shadow);
    assert(GetLastTextColor(0) == 2);
    assert(GetLastTextColor(2) == 1);
    assert(GetLastTextColor(1) == 3);

    /* AddTextPrinter fails cleanly when fontTable is unset. */
    fontTable = NULL;
    {
        struct TextPrinterTemplate tmpl = {0};
        assert(AddTextPrinter(&tmpl, 0, NULL) == FALSE);
    }
    return 0;
}
