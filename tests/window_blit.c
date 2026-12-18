/* Exercise reconstructed blit and window routines on synthetic buffers only. */
#include <assert.h>
#include <string.h>
#include "../src/blit.h"
#include "../src/blit.c"

struct Window gWindows[32];
bool32 gWindowTileAutoAllocEnabled;
u8 gWindowClearTile;
void *gWindowBgTilemapBuffers[4];
const struct WindowTemplate sDummyWindowTemplate = {0xFF, 0, 0, 0, 0, 0, 0};

void *Alloc(unsigned int size) { (void)size; return NULL; }
void Free(void *data) { (void)data; }
void *GetBgTilemapBuffer(u8 bg) { (void)bg; return NULL; }
void SetBgTilemapBuffer(u8 bg, void *tilemap) { (void)bg; (void)tilemap; }
u16 GetBgAttribute(u8 bg, u8 attributeId) { (void)bg; (void)attributeId; return 0; }
void CopyBgTilemapBufferToVram(u8 bg) { (void)bg; }
u16 LoadBgTiles(u8 bg, const void *src, u16 size, u16 destOffset) { (void)bg; (void)src; (void)size; (void)destOffset; return 0; }
void FillBgTilemapBufferRect(u8 bg, u16 tileNum, u8 x, u8 y, u8 width, u8 height, u8 palette) { (void)bg; (void)tileNum; (void)x; (void)y; (void)width; (void)height; (void)palette; }
void WriteSequenceToBgTilemapBuffer(u8 bg, u16 firstTileNum, u8 x, u8 y, u8 width, u8 height, u8 paletteSlot, s16 tileNumDelta) { (void)bg; (void)firstTileNum; (void)x; (void)y; (void)width; (void)height; (void)paletteSlot; (void)tileNumDelta; }
int BgTileAllocOp(int bg, int offset, int count, int mode) { (void)bg; (void)offset; (void)count; (void)mode; return -1; }
void CpuSet(const void *src, void *dest, u32 control) { (void)src; (void)dest; (void)control; }
void CpuFastSet(const void *src, void *dest, u32 control) { (void)src; (void)dest; (void)control; }
void LZ77UnCompWram(const void *src, void *dest) { (void)src; (void)dest; }

#include "../src/window.c"

static int sCallbackCount;
static u8 sCallbackBg;
static u8 sCallbackPal;

static void TestWindowCallback(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 pal)
{
    (void)left;
    (void)top;
    (void)width;
    (void)height;
    sCallbackCount++;
    sCallbackBg = bg;
    sCallbackPal = pal;
}

int main(void)
{
    /* 1. FillBitmapRect4Bit: 8x8 tile, fill x=[1..3), y=[0..2) with color 5 */
    u8 dst4[32];
    struct Bitmap bmp4 = { dst4, 8, 8 };
    memset(dst4, 0, sizeof(dst4));
    FillBitmapRect4Bit(&bmp4, 1, 0, 2, 2, 5);
    /* Row 0: pixel 0=0, pixel 1=5 -> byte 0 = 0x50; pixel 2=5, pixel 3=0 -> byte 1 = 0x05 */
    assert(dst4[0] == 0x50);
    assert(dst4[1] == 0x05);
    assert(dst4[4] == 0x50);
    assert(dst4[5] == 0x05);
    assert(dst4[8] == 0x00);

    /* 2. BlitBitmapRect4Bit with colorKey=0 preserves destination where src pixel is 0 */
    u8 src4[32];
    struct Bitmap sbmp4 = { src4, 8, 8 };
    memset(src4, 0, sizeof(src4));
    src4[0] = 0x30; /* pixel 0 = 0 (transparent), pixel 1 = 3 */
    memset(dst4, 0x77, sizeof(dst4));
    BlitBitmapRect4Bit(&sbmp4, &bmp4, 0, 0, 0, 0, 2, 1, 0);
    assert(dst4[0] == 0x37); /* pixel 0 kept 7, pixel 1 became 3 */

    /* 3. BlitBitmapRect4BitWithoutColorKey overwrites pixel 0 with 0 */
    BlitBitmapRect4BitWithoutColorKey(&sbmp4, &bmp4, 0, 0, 0, 0, 2, 1);
    assert(dst4[0] == 0x30);

    /* 4. FillBitmapRect8Bit & BlitBitmapRect4BitTo8Bit with palette offset 2 */
    u8 dst8[64];
    struct Bitmap bmp8 = { dst8, 8, 8 };
    FillBitmapRect8Bit(&bmp8, 0, 0, 8, 8, 0xAA);
    assert(dst8[0] == 0xAA && dst8[63] == 0xAA);
    BlitBitmapRect4BitTo8Bit(&sbmp4, &bmp8, 0, 0, 0, 0, 2, 1, 0, 2);
    assert(dst8[0] == 0xAA); /* pixel 0 skipped by colorKey 0 */
    assert(dst8[1] == 0x23); /* (2 << 4) + 3 */

    /* 5. Window attributes (mutable vs read-only negative checks) & callback */
    u8 winBuf[64];
    gWindows[0].window.bg = 1;
    gWindows[0].window.tilemapLeft = 2;
    gWindows[0].window.tilemapTop = 3;
    gWindows[0].window.width = 1;
    gWindows[0].window.height = 2;
    gWindows[0].window.paletteNum = 4;
    gWindows[0].window.baseBlock = 10;
    gWindows[0].tileData = winBuf;

    assert(SetWindowAttribute(0, WINDOW_TILEMAP_LEFT, 6) == FALSE);
    assert(GetWindowAttribute(0, WINDOW_TILEMAP_LEFT) == 6);
    assert(SetWindowAttribute(0, WINDOW_PALETTE_NUM, 9) == FALSE);
    assert(GetWindowAttribute(0, WINDOW_PALETTE_NUM) == 9);
    assert(SetWindowAttribute(0, WINDOW_BG, 2) == TRUE);
    assert(GetWindowAttribute(0, WINDOW_BG) == 1);
    assert(SetWindowAttribute(0, WINDOW_WIDTH, 5) == TRUE);
    assert(GetWindowAttribute(0, WINDOW_WIDTH) == 1);
    assert(GetWindowAttribute(0, 99) == 0);

    CallWindowFunction(0, TestWindowCallback);
    assert(sCallbackCount == 1 && sCallbackBg == 1 && sCallbackPal == 9);

    /* 6. ScrollWindow down (direction 0) by 1 pixel row shifts row 1->0 and fills bottom */
    memset(winBuf, 0, sizeof(winBuf));
    winBuf[4] = 0x12; /* row 1 of top tile */
    winBuf[32] = 0x34; /* row 0 of bottom tile */
    ScrollWindow(0, 0, 1, 0xFF);
    assert(winBuf[0] == 0x12);
    assert(winBuf[28] == 0x34);
    assert(winBuf[60] == 0xFF);
    return 0;
}
