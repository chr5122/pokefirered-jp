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
    Unit(0x8900, 0x89F4, 'string'),
)

# Thumb entry points still supplied by the local input.
IMPORTS = {
    0x295C: 'ArenaAlloc',
    0x2A08: 'ArenaFree',
    0x2AE8: 'ArenaAllocZeroed',
    0x2B28: 'ArenaCheck',
}
RAM = {'heapBase': 0x03000A38, 'heapCapacity': 0x03000A3C, 'fontTable': 0x03003DD0}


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
