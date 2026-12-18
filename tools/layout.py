"""Japanese cartridge revision 0. Offsets exclude the 0x08000000 bus base."""
from typing import NamedTuple

BASE = 0x08000000
SIZE = 0x1000000


class Target(NamedTuple):
    code: bytes
    sha256: str


TARGETS = {
    'firered': Target(b'BPRJ', '1e4af44b0c75cc8649bfb8649dc4ae5850bf5358bd6b9cd0bf779c99f9db1486'),
    'leafgreen': Target(b'BPGJ', '2957b392dc09fc8df45a660af5493368d7bd378d299862f4cc115998e9da0bf2'),
}


class Unit(NamedTuple):
    start: int
    end: int
    name: str


# Only sections rebuilt from C appear here. Both JP ROMs share these offsets.
UNITS = (
    Unit(0x292C, 0x295C, 'arena_init'),
    Unit(0x2B80, 0x2C1C, 'heap'),
    Unit(0x2C1C, 0x2C28, 'text_init'),
    Unit(0x2C28, 0x3AEC, 'text_printer'),
    Unit(0x3AEC, 0x4A2C, 'window'),
    Unit(0x4A2C, 0x5000, 'blit'),
    Unit(0x5000, 0x5348, 'window_8bpp'),
    Unit(0x5348, 0x668C, 'text'),
    Unit(0x8870, 0x8900, 'name_fields'),
    Unit(0x8900, 0x89F4, 'string'),
    Unit(0x8B48, 0x8C34, 'expand'),
    Unit(0x8C94, 0x8E00, 'placeholders'),
)

# These code sections move independently across versions.
TARGET_UNITS = {
    'firered': (Unit(0x13D3D4, 0x13D468, 'dynamic_slots'),),
    'leafgreen': (Unit(0x13D3AC, 0x13D440, 'dynamic_slots'),),
}

# Shared Thumb entry points still supplied by the local input.
IMPORTS = {
    0x14F0: 'BgTileAllocOp',
    0x17D0: 'LoadBgTiles',
    0x1AA8: 'GetBgAttribute',
    0x1FA0: 'SetBgTilemapBuffer',
    0x2008: 'GetBgTilemapBuffer',
    0x20BC: 'CopyBgTilemapBufferToVram',
    0x2554: 'FillBgTilemapBufferRect',
    0x2590: 'WriteSequenceToBgTilemapBuffer',
    0x295C: 'ArenaAlloc',
    0x2A08: 'ArenaFree',
    0x2AE8: 'ArenaAllocZeroed',
    0x2B28: 'ArenaCheck',
    0x6B08: 'CreateSprite',
    0x6DFC: 'DestroySprite',
    0x8258: 'LoadSpriteSheet',
    0x82C8: 'FreeSpriteTilesByTag',
    0x84A4: 'LoadSpritePalette',
    0x85AC: 'FreeSpritePaletteByTag',
    0x71A44: 'PlayBGM',
    0x71A70: 'PlaySE',
    0x71B84: 'IsSEPlaying',
}

# Target-specific Thumb entry points (e.g. libgcc call_via thunks, m4a, text utils).
TARGET_IMPORTS = {
    'firered': {
        0x0F8A38: 'GetFontAttribute',
        0x1C1228: 'm4aMPlayContinue',
        0x1C18F8: 'm4aMPlayStop',
        0x1C7A84: 'CpuFastSet',
        0x1C7A88: 'CpuSet',
        0x1C7A90: 'LZ77UnCompWram',
        0x1C7AC8: '_call_via_r0',
        0x1C7ACC: '_call_via_r1',
        0x1C7AD0: '_call_via_r2',
        0x1C7AE0: '_call_via_r6',
        0x1C7AE8: '_call_via_r8',
    },
    'leafgreen': {
        0x0F8A10: 'GetFontAttribute',
        0x1C1204: 'm4aMPlayContinue',
        0x1C18D4: 'm4aMPlayStop',
        0x1C7A60: 'CpuFastSet',
        0x1C7A64: 'CpuSet',
        0x1C7A6C: 'LZ77UnCompWram',
        0x1C7AA4: '_call_via_r0',
        0x1C7AA8: '_call_via_r1',
        0x1C7AAC: '_call_via_r2',
        0x1C7ABC: '_call_via_r6',
        0x1C7AC4: '_call_via_r8',
    },
}

# Target-specific ROM data symbols still supplied by the local input.
TARGET_SYMBOLS = {
    'firered': {
        'sHonorificFemale': 0x083DD1E0,
        'sHonorificMale': 0x083DD1DD,
        'sRivalDefaultMale': 0x083DD210,
        'sRivalDefaultFemale': 0x083DD20C,
        'sVersionName': 0x083DD1EA,
        'sTeam1': 0x083DD1F2,
        'sTeam2': 0x083DD1EE,
        'sLeader1': 0x083DD1FB,
        'sLeader2': 0x083DD1F6,
        'sLegend1': 0x083DD206,
        'sLegend2': 0x083DD200,
        'sPlaceholderFunctions': 0x081F1364,
        'sEmptyString': 0x083DD1DC,
        'sFontHalfRowOffsets': 0x081CDF40,
        'sDummyWindowTemplate': 0x081CE040,
        'sDownArrowTiles': 0x081CE048,
        'sDownArrowYCoords': 0x081CE548,
        'sWindowVerticalScrollSpeeds': 0x081CE54C,
        'sGlyphWidthFuncs': 0x081CE550,
        'sSpriteSheets_TextCursor': 0x081CE580,
        'sSpritePalettes_TextCursor': 0x081CE598,
        'sSpriteTemplate_TextCursor': 0x081CE5A8,
        'sKeypadIcons': 0x081CE5C0,
        'gKeypadIconTiles': 0x081CE5F4,
        'sFontSmallJapaneseGlyphs': 0x081CEDF4,
        'sFontTallJapaneseGlyphs': 0x081D2DF4,
        'sFontNormalJapaneseGlyphs': 0x081D6DF4,
        'sFontNormalJapaneseGlyphWidths': 0x081DEDF4,
        'sFontMaleJapaneseGlyphs': 0x081DEF0C,
        'sFontMaleJapaneseGlyphWidths': 0x081E6F0C,
        'sFontFemaleJapaneseGlyphs': 0x081E7024,
        'sFontFemaleJapaneseGlyphWidths': 0x081EF024,
        'sFontBoldJapaneseGlyphs': 0x081EF13C,
    },
    'leafgreen': {
        'sHonorificFemale': 0x083DD050,
        'sHonorificMale': 0x083DD04D,
        'sRivalDefaultMale': 0x083DD080,
        'sRivalDefaultFemale': 0x083DD07C,
        'sVersionName': 0x083DD054,
        'sTeam1': 0x083DD05E,
        'sTeam2': 0x083DD062,
        'sLeader1': 0x083DD066,
        'sLeader2': 0x083DD06B,
        'sLegend1': 0x083DD070,
        'sLegend2': 0x083DD076,
        'sPlaceholderFunctions': 0x081F1340,
        'sEmptyString': 0x083DD04C,
        'sFontHalfRowOffsets': 0x081CDF1C,
        'sDummyWindowTemplate': 0x081CE01C,
        'sDownArrowTiles': 0x081CE024,
        'sDownArrowYCoords': 0x081CE524,
        'sWindowVerticalScrollSpeeds': 0x081CE528,
        'sGlyphWidthFuncs': 0x081CE52C,
        'sSpriteSheets_TextCursor': 0x081CE55C,
        'sSpritePalettes_TextCursor': 0x081CE574,
        'sSpriteTemplate_TextCursor': 0x081CE584,
        'sKeypadIcons': 0x081CE59C,
        'gKeypadIconTiles': 0x081CE5D0,
        'sFontSmallJapaneseGlyphs': 0x081CEDD0,
        'sFontTallJapaneseGlyphs': 0x081D2DD0,
        'sFontNormalJapaneseGlyphs': 0x081D6DD0,
        'sFontNormalJapaneseGlyphWidths': 0x081DEDD0,
        'sFontMaleJapaneseGlyphs': 0x081DEEE8,
        'sFontMaleJapaneseGlyphWidths': 0x081E6EE8,
        'sFontFemaleJapaneseGlyphs': 0x081E7000,
        'sFontFemaleJapaneseGlyphWidths': 0x081EF000,
        'sFontBoldJapaneseGlyphs': 0x081EF118,
    },
}

RAM = {
    'sDynamicSlots': 0x0203F2C0,
    'gStringVar1': 0x02021C4C,
    'gStringVar2': 0x02021C60,
    'gStringVar3': 0x02021C74,
    'gStringUnknown': 0x02022070,
    'gSaveBlock1Ptr': 0x03005048,
    'sTempTextPrinter': 0x02020010,
    'sTextPrinters': 0x02020030,
    'gWindows': 0x02020430,
    'sWindow8BitPtr': 0x020205B0,
    'sWindow8BitSize': 0x020205B4,
    'gSprites': 0x020205B8,
    'gStringVar1': 0x02021C4C,
    'gStringVar2': 0x02021C60,
    'gStringVar3': 0x02021C74,
    'gQuestLogState': 0x0203AD72,
    'heapBase': 0x03000A38,
    'heapCapacity': 0x03000A3C,
    'sFontHalfRowLookupTable': 0x03000A40,
    'sLastTextBgColor': 0x03000AE2,
    'sLastTextFgColor': 0x03000AE4,
    'sLastTextShadowColor': 0x03000AE6,
    'gMain': 0x03003130,
    'gWindowTileAutoAllocEnabled': 0x03003DCC,
    'fontTable': 0x03003DD0,
    'gGlyphInfo': 0x03003DE0,
    'gWindowClearTile': 0x03003E70,
    'gWindowBgTilemapBuffers': 0x03003E80,
    'gTextFlags': 0x03003E90,
    'gSaveBlock2Ptr': 0x0300504C,
    'gMPlayInfo_BGM': 0x03007350,
}


def partition(units, size):
    """Emit a gap-free partition. None marks original input, never matched C."""
    cursor = 0
    names = set()
    for start, end, name in units:
        if not (cursor <= start < end <= size) or start % 4 or end % 4:
            raise ValueError(f'invalid range for {name}')
        if not name or name in names:
            raise ValueError(f'duplicate or empty unit: {name}')
        names.add(name)
        if cursor < start:
            yield cursor, start, None
        yield start, end, name
        cursor = end
    if cursor < size:
        yield cursor, size, None
