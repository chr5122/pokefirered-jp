import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import build
from layout import BASE, TARGETS, Unit, UNITS, SIZE, partition


class MatchingTests(unittest.TestCase):
    def test_regions(self):
        spans = list(partition(UNITS, SIZE))
        self.assertEqual(spans[0][0], 0)
        self.assertEqual(spans[-1][1], SIZE)
        for left, right in zip(spans, spans[1:]):
            self.assertEqual(left[1], right[0])
        for game in TARGETS:
            units = build.units_for(game)
            self.assertEqual({u.name for u in units}, {p.stem for p in (ROOT / 'src').glob('*.c')})
            self.assertEqual(sum(b - a for a, b, _ in partition(units, SIZE)), SIZE)

    def test_bad_regions(self):
        for bad in (Unit(4, 12, 'b'), Unit(8, 8, 'b'), Unit(9, 12, 'b'),
                    Unit(8, 20, 'b'), Unit(8, 12, 'a')):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                list(partition([Unit(0, 8, 'a'), bad], 16))

    def test_identity(self):
        raw = bytearray(256)
        raw[0xac:0xb0] = b'BPRJ'
        target = TARGETS['firered']._replace(sha256=build.digest(raw))
        with patch.object(build, 'SIZE', len(raw)):
            build.identify(raw, target)
            for offset in (0xac, 0xbc, 0xff):
                altered = raw.copy()
                altered[offset] ^= 1
                with self.assertRaises(ValueError):
                    build.identify(altered, target)
            with self.assertRaises(ValueError):
                build.identify(raw[:-1], target)

    def test_wrong_code(self):
        with self.assertRaisesRegex(ValueError, '0x101'):
            build.compare(b'ab', b'ac', 0x100)
        with self.assertRaisesRegex(ValueError, 'length'):
            build.compare(b'ab', b'a')

    def test_no_fallback_bytes(self):
        data = bytes(range(32))
        units = [Unit(4, 12, 'one'), Unit(12, 16, 'two'), Unit(20, 32, 'three')]
        with tempfile.TemporaryDirectory() as tmp, patch.multiple(
                build, SIZE=32, UNITS=units, IMPORTS={16: 'TestFunction'},
                TARGET_IMPORTS={}, TARGET_SYMBOLS={}, TARGET_UNITS={}):
            work = Path(tmp)
            self.assertEqual(build.generate_layout(work, data), 8)
            self.assertEqual((work / 'unmatched.bin').read_bytes(), data[:4] + data[16:20])
            with patch.object(build, 'IMPORTS', {12: 'AlreadyCompiled'}):
                with self.assertRaises(ValueError):
                    build.generate_layout(work, data)

    def test_target_imports_and_symbols(self):
        data = bytes(range(32))
        units = [Unit(4, 12, 'one')]
        with tempfile.TemporaryDirectory() as tmp, patch.multiple(
                build, SIZE=32, UNITS=units, RAM={'ramSym': 0x03000000}, TARGET_UNITS={},
                IMPORTS={16: 'SharedFn'},
                TARGET_IMPORTS={'firered': {20: 'TargetFn'}},
                TARGET_SYMBOLS={'firered': {'romTable': BASE + 24}}):
            work = Path(tmp)
            self.assertEqual(build.generate_layout(work, data, 'firered'), 24)
            self.assertIn('TargetFn:', (work / 'original.s').read_text())
            self.assertIn(f'romTable = {BASE + 24:#x};', (work / 'layout.ld').read_text())

            with patch.object(build, 'TARGET_IMPORTS', {'firered': {16: 'ClashFn'}}):
                with self.assertRaisesRegex(ValueError, 'duplicate import'):
                    build.generate_layout(work, data, 'firered')

            with patch.object(build, 'TARGET_IMPORTS', {'firered': {8: 'InsideC'}}):
                with self.assertRaisesRegex(ValueError, 'overlaps C'):
                    build.generate_layout(work, data, 'firered')

            with patch.object(build, 'TARGET_SYMBOLS', {'firered': {'ramSym': BASE + 24}}):
                with self.assertRaisesRegex(ValueError, 'duplicate symbol'):
                    build.generate_layout(work, data, 'firered')

            with patch.object(build, 'TARGET_SYMBOLS', {'firered': {'badRom': BASE + 64}}):
                with self.assertRaisesRegex(ValueError, 'outside ROM'):
                    build.generate_layout(work, data, 'firered')

    def test_strings(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'strings'
            subprocess.run([os.environ.get('CC', 'cc'), '-std=c99', '-Wall', '-Werror',
                            str(ROOT / 'tests/strings.c'), '-o', exe], check=True)
            subprocess.run([exe], check=True)

    def test_text(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'text'
            subprocess.run([os.environ.get('CC', 'cc'), '-std=c99', '-Wall', '-Werror',
                            str(ROOT / 'tests/text.c'), '-o', exe], check=True)
            subprocess.run([exe], check=True)

    def test_fields(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'fields'
            subprocess.run([os.environ.get('CC', 'cc'), '-std=c99', '-Wall', '-Werror',
                            str(ROOT / 'tests/fields.c'), str(ROOT / 'src/string.c'),
                            '-o', exe], check=True)
            subprocess.run([exe], check=True)

    def test_moved_code(self):
        data = bytes(range(24))
        moved = {'firered': (Unit(8, 12, 'second'),),
                 'leafgreen': (Unit(16, 20, 'second'),)}
        with tempfile.TemporaryDirectory() as tmp, patch.multiple(
                build, SIZE=24, UNITS=(Unit(0, 4, 'first'),), IMPORTS={},
                TARGET_UNITS=moved, TARGET_IMPORTS={}, TARGET_SYMBOLS={}):
            work = Path(tmp)
            for game, (section,) in moved.items():
                self.assertEqual(build.generate_layout(work, data, game), 16)
                self.assertEqual((work / 'unmatched.bin').read_bytes(),
                                 data[4:section.start] + data[section.end:])
            moved['firered'] = (Unit(0, 4, 'second'),)
            with self.assertRaises(ValueError):
                build.generate_layout(work, data, 'firered')

    def test_window_blit(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'window_blit'
            subprocess.run([os.environ.get('CC', 'cc'), '-std=c99', '-Wall', '-Werror', '-Wno-pointer-to-int-cast',
                            str(ROOT / 'tests/window_blit.c'), '-o', exe], check=True)
            subprocess.run([exe], check=True)
