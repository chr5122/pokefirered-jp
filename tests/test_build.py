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
from layout import TARGETS, Unit, UNITS, SIZE, partition


class MatchingTests(unittest.TestCase):
    def test_regions(self):
        spans = list(partition(UNITS, SIZE))
        self.assertEqual(spans[0][0], 0)
        self.assertEqual(spans[-1][1], SIZE)
        for left, right in zip(spans, spans[1:]):
            self.assertEqual(left[1], right[0])
        self.assertEqual({u.name for u in UNITS}, {p.stem for p in (ROOT / 'src').glob('*.c')})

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
                build, SIZE=32, UNITS=units, IMPORTS={16: 'TestFunction'}):
            work = Path(tmp)
            self.assertEqual(build.generate_layout(work, data), 8)
            self.assertEqual((work / 'unmatched.bin').read_bytes(), data[:4] + data[16:20])
            with patch.object(build, 'IMPORTS', {12: 'AlreadyCompiled'}):
                with self.assertRaises(ValueError):
                    build.generate_layout(work, data)

    def test_strings(self):
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'strings'
            subprocess.run([os.environ.get('CC', 'cc'), '-std=c99', '-Wall', '-Werror',
                            str(ROOT / 'tests/strings.c'), '-o', exe], check=True)
            subprocess.run([exe], check=True)
