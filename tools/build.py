"""Strict matching build. No ROM fallback for a compiled unit."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

from layout import (BASE, IMPORTS, RAM, SIZE, TARGET_IMPORTS, TARGET_SYMBOLS,
                    TARGETS, TARGET_UNITS, UNITS, partition)

ROOT = Path(__file__).resolve().parents[1]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def identify(data, target):
    if len(data) != SIZE:
        raise ValueError(f'expected {SIZE} bytes, received {len(data)}')
    if data[0xac:0xb0] != target.code or data[0xbc] != 0:
        raise ValueError(f'expected {target.code.decode()} Japanese revision 0')
    if digest(data) != target.sha256:
        raise ValueError('unrecognized SHA-256, please check the original dump')


def compare(expected, actual, origin=0):
    if len(expected) != len(actual):
        raise ValueError(f'length at {origin:#x}: expected {len(expected)}, got {len(actual)}')
    if expected != actual:
        i = next(i for i, (x, y) in enumerate(zip(expected, actual)) if x != y)
        raise ValueError(f'mismatch at {origin + i:#x}: expected {expected[i]:02x}, got {actual[i]:02x}')


def compile_unit(run, compiler, unit):
    source = ROOT / 'src' / (unit.name + '.c')
    pre = run('arm-none-eabi-gcc', '-E', '-P', '-nostdinc', str(source))
    asm = run(compiler, '-mthumb-interwork', '-O2', '-fhex-asm', '-Werror',
              '-o', '-', '-', data=pre)
    run('arm-none-eabi-as', '-mcpu=arm7tdmi', '-o', unit.name + '.o', '-',
        data=asm + b'\n.text\n.align 2, 0\n')


def units_for(game):
    return tuple(sorted((*UNITS, *TARGET_UNITS.get(game, ()))))


def generate_layout(work, data, game=None):
    units = units_for(game)
    # Only the complement of the selected units goes to the assembler. Imported symbols
    # are marked Thumb so the linker can emit direct calls without veneers.
    asm = ['.thumb']
    symbols = dict(RAM)
    if game is not None:
        for name, addr in TARGET_SYMBOLS.get(game, {}).items():
            if name in symbols:
                raise ValueError(f'duplicate symbol: {name}')
            if not (BASE <= addr < BASE + SIZE):
                raise ValueError(f'target symbol outside ROM: {name}')
            symbols[name] = addr
    ld = [f'{name} = {addr:#x};' for name, addr in symbols.items()] + ['SECTIONS {']
    raw = bytearray()
    pending = dict(IMPORTS)
    if game is not None:
        for offset, symbol in TARGET_IMPORTS.get(game, {}).items():
            if offset in pending:
                raise ValueError(f'duplicate import offset: {offset:#x}')
            pending[offset] = symbol
    for start, end, name in partition(units, SIZE):
        if name:
            selector = f'{name}.o(.text)'
        else:
            name = f'gap_{start:x}'
            selector = f'original.o(.{name})'
            asm.append(f'.section .{name},"ax",%progbits')
            pos = start
            for offset in sorted(k for k in pending if start <= k < end) + [end]:
                if offset > pos:
                    asm.append(f'.incbin "unmatched.bin", {len(raw)}, {offset - pos}')
                    raw.extend(data[pos:offset])
                if offset != end:
                    symbol = pending.pop(offset)
                    asm.extend([f'.global {symbol}', '.thumb_func', f'{symbol}:'])
                pos = offset
        ld.append(f'.{name} {BASE + start:#x} : {{ {selector} }}')
        ld.append(f'ASSERT(SIZEOF(.{name}) == {end-start}, "wrong size: {name}")')
    if pending:
        raise ValueError(f'import overlaps C or lies outside ROM: {pending}')
    ld += ['.unexpected : { *(.data* .rodata* .bss* COMMON) }',
           'ASSERT(SIZEOF(.unexpected) == 0, "unexpected data section")', '}']
    (work / 'unmatched.bin').write_bytes(raw)
    (work / 'original.s').write_text('\n'.join(asm) + '\n')
    (work / 'layout.ld').write_text('\n'.join(ld) + '\n')
    return len(raw)


def build(game, rom, compiler):
    target = TARGETS[game]
    units = units_for(game)
    dest = ROOT / 'build' / game
    if dest.resolve() in rom.resolve().parents:
        raise ValueError('keep input outside the output directory')
    data = rom.read_bytes()
    identify(data, target)
    dest.mkdir(parents=True, exist_ok=True)
    if os.sep in compiler:
        compiler = str(Path(compiler).resolve())
    with tempfile.TemporaryDirectory(dir=dest) as temp:
        work = Path(temp)

        def run(*command, data=None):
            return subprocess.run(command, cwd=work, input=data, check=True,
                                  stdout=subprocess.PIPE).stdout

        for unit in units:
            compile_unit(run, compiler, unit)
        raw_size = generate_layout(work, data, game)
        run('arm-none-eabi-as', '-mcpu=arm7tdmi', '-o', 'original.o', 'original.s')
        run('arm-none-eabi-ld', '-T', 'layout.ld', '-Map', game + '.map',
            '-o', game + '.elf', 'original.o', *(u.name + '.o' for u in units))
        run('arm-none-eabi-objcopy', '-O', 'binary', game + '.elf', game + '.gba')
        rebuilt = (work / (game + '.gba')).read_bytes()
        for start, end, name in units:
            compare(data[start:end], rebuilt[start:end], start)
        compare(data, rebuilt)
        report = {'game': game, 'input_sha256': digest(data), 'output_sha256': digest(rebuilt),
                  'bytes_from_input': raw_size, 'bytes_from_c_sections': SIZE - raw_size,
                  'units': [u._asdict() for u in units]}
        (work / 'match.json').write_text(json.dumps(report, indent=2) + '\n')
        for filename in (game + '.elf', game + '.map', game + '.gba', 'match.json'):
            (work / filename).replace(dest / filename)
        print(f'{game}: {len(rebuilt)} bytes MATCH {digest(rebuilt)} '
              f'({SIZE - raw_size} bytes in C sections)')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', choices=TARGETS)
    parser.add_argument('rom', type=Path)
    parser.add_argument('--agbcc', default='agbcc')
    args = parser.parse_args()
    try:
        build(args.game, args.rom, args.agbcc)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(f'build failed: {error}')
