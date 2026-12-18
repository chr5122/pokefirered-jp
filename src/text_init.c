/* The font descriptor layout is still opaque. */
extern const void *fontTable;

void SetFontsPointer(const void *fonts)
{
    fontTable = fonts;
}
