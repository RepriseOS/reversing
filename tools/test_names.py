# SPDX-License-Identifier: GPL-3.0-only
import contextlib
import io
import tempfile
import unittest
from pathlib import Path

import names

import symbols

HEADER = """\
#define OSOS_RUNTIME_BASE 0x08000000
#define OSOS_NATIVE_HEAP_BASE 0x08b3b1b0
#define DRAM_END 0xc000000
#define IRAM_BASE 0x22000000
#define IRAM_END 0x22040000
#define MMIO_BASE 0x38000000
#define ADDR_Foo_Run 0x08123456
#define SITE_Foo_Run_call 0x08123460
#define RES_Menu_Item 0x0dad0c7b
#define RES_Menu_Items 0x00000004
#define Resource_String 0x53747220
#define MediaField_Compilation 0x80000000
#define Model_notify_method 0x58
"""


class Names(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.root = Path(self.directory.name)
        self.header = self.root / "osos-2.0.5.h"
        self.header.write_text(HEADER)
        self.source = self.root / "src"
        self.source.mkdir()

    def tearDown(self):
        self.directory.cleanup()

    def run_check(self, name, text, allow=None):
        (self.source / name).write_text(text)
        return list(names.check([self.source], self.header, allow))

    def test_named_value_by_value(self):
        found = self.run_check("a.c", "x = 0x0c000000;\ny = 0x8123456u;\n")
        self.assertEqual(len(found), 2)
        self.assertIn("is DRAM_END", found[0])
        self.assertIn("is ADDR_Foo_Run", found[1])

    def test_python_rust_and_decimal(self):
        rust = (
            "const A: u32 = 0x0812_3456;\n"
            "const B: u32 = 0x08123456u32;\n"
            "const C: usize = 0x0812_3456_usize;\n"
            "const D: u64 = 0x08123456LLU;\n"
        )
        found = self.run_check("a.rs", rust)
        self.assertEqual(len(found), 4)
        self.assertTrue(all("is ADDR_Foo_Run" in line for line in found))
        found = self.run_check("b.json", '{"base": 134217728}\n')
        self.assertIn("is OSOS_RUNTIME_BASE", found[-1])

    def test_ranges_skip_decimals_and_table_rows(self):
        text = (
            "seed = 1013904223u;\n"
            "table = {0x3c500100, 0x3c600200, 0x3c700300};\n"
            "named = {0x3c500100, 0x08123456, 0x3c700300};\n"
        )
        found = self.run_check("a.c", text)
        self.assertEqual(len(found), 1)
        self.assertIn(":3: 0x08123456 is ADDR_Foo_Run", found[0])

    def test_single_bit_base(self):
        found = self.run_check("a.c", "a = 0x08000000;\n")
        self.assertIn("is OSOS_RUNTIME_BASE", found[0])

    def test_unnamed_in_ranges(self):
        text = "a = 0x080da1ac;\nb = 0x22010000;\nc = 0x3c800000;\nd = 0x0dad0001;\n"
        found = self.run_check("a.c", text)
        self.assertEqual(
            [line.split(" lies in ")[1].split(" and")[0] for line in found],
            ["the OSOS image", "IRAM", "MMIO", "the RES_ range"],
        )

    def test_outside_ranges_and_small_values(self):
        text = "a = 0xe51ff004;\nb = 0x04;\nc = 0x3f0881cd;\nd = 0x80000000u;\n"
        self.assertEqual(self.run_check("a.c", text), [])

    def test_resource_indexes_are_not_a_range(self):
        self.assertEqual(self.run_check("a.c", "i = 0x00000004;\n"), [])

    def test_offsets(self):
        text = (
            "a = RV_FIELD(obj, 0xb0, void *);\n"
            "b = RV_FIELD(obj, 0, void *);\n"
            "c = RV_METHOD(RV_FIELD(obj, 0, void *), 0x58, fn);\n"
            "d = osos_method(controller, 0x130);\n"
            "e = vtable[0x58 / 4];\n"
            "f = *(void **)((unsigned char *)controller + 0xb0);\n"
            "g = RV_FIELD(obj, Model_notify_method, void *);\n"
            "h = RV_FIELD(obj,\n"
            "             0x48, int);\n"
            'i = RV_FIELD("),", 0x10, int);\n'
            "j = (uint8_t *)ctx->view + 0x20;\n"
            "k = RV_FIELD(obj, 010, int);\n"
            "l = RV_FIELD(obj, 0x10UL, int);\n"
            "m = RV_FIELD(obj, // don't\n"
            "             0x18, int);\n"
            "n = RV_FIELD(obj,\n"
            "             0x1c, int); // raw: stock layout\n"
        )
        found = self.run_check("a.c", text)
        self.assertEqual(
            [int(line.split(":")[1]) for line in found],
            [1, 3, 4, 5, 6, 9, 10, 11, 13, 15],
        )

    def test_vtable_slots_exclude_array_sizes(self):
        text = (
            "int samples[1024 / 4];\n"
            "x = samples[16 / 4];\n"
            "y = obj->vtable [0x58 / 4];\n"
            "z = view_vtable[24 / 4];\n"
        )
        found = self.run_check("a.c", text)
        self.assertEqual([line.split(":")[1] for line in found], ["3", "4"])

    def test_offset_line_with_comments(self):
        text = (
            "a = RV_FIELD(p, /* field */\n"
            " 0x48, int); // raw: fixture\n"
            "b = RV_METHOD(p, /* first\n"
            " second */\n"
            " 0x54, fn);\n"
            "c = osos_method(p, // method\n"
            " 0x58); // raw: fixture\n"
        )
        found = self.run_check("a.c", text)
        self.assertEqual(len(found), 1)
        self.assertIn("a.c:5: RV_METHOD offset 0x54", found[0])

    def test_offset_values_allowed(self):
        allow = self.root / "allow"
        allow.write_text("0x48\n")
        found = self.run_check("a.c", "a = RV_FIELD(obj, 0x48, int);\n", allow)
        self.assertEqual(found, [])

    def test_offsets_only_in_c(self):
        self.assertEqual(self.run_check("a.py", "x = vtable[0x58 / 4]\n"), [])

    def test_marker_expected_and_allow(self):
        text = "a = 0x08123456; /* raw: stock value */\nb = 0x08123456; // raw:\n"
        self.assertEqual(len(self.run_check("a.c", text)), 1)
        (self.source / "a.c").unlink()
        toml = (
            'address = "SITE_Foo_Run_call"\nexpected = 0x08123456\n'
            'site = { address = "SITE_Foo_Run_call", expected = 0x08123456 }\n'
        )
        self.assertEqual(self.run_check("manifest.toml", toml), [])
        vendored = self.source / "vendor"
        vendored.mkdir()
        (vendored / "lib.c").write_text("a = 0x08123456;\n")
        allow = self.root / "allow"
        allow.write_text("# vendored\n./src/vendor/\n0x080da1ac\n")
        found = self.run_check("b.c", "a = 0x080da1ac;\n", allow)
        self.assertEqual(found, [])

    def test_generated_files_skipped(self):
        (self.source / "osos-2.0.5.h").write_text(HEADER)
        (self.source / "osos-2.0.5.ld").write_text("Foo = 0x08123456;\n")
        (self.source / "osos-2.0.5.json").write_text('{"at": 135410774}\n')
        self.assertEqual(self.run_check("a.c", ""), [])

    def test_build_above_root(self):
        root = self.root / "build" / "src"
        (root / "build").mkdir(parents=True)
        (root / "a.c").write_text("a = 0x08123456;\n")
        (root / "build" / "b.c").write_text("b = 0x08123456;\n")
        found = list(names.check([root], self.header))
        self.assertEqual(len(found), 1)
        self.assertIn("a.c:1:", found[0])

    def test_warn_exits_zero(self):
        (self.source / "a.c").write_text("a = 0x08123456;\n")
        argv = ["--header", str(self.header), str(self.source)]
        with contextlib.redirect_stdout(io.StringIO()) as out:
            with contextlib.redirect_stderr(io.StringIO()):
                self.assertEqual(names.main(argv), 1)
                self.assertEqual(names.main(["--warn", *argv]), 0)
        self.assertIn("is ADDR_Foo_Run", out.getvalue())

    def test_generated_header(self):
        data = symbols.load(symbols.ROOT / "symbols/osos-2.0.5")
        self.header.write_text(symbols.header(data))
        by_value, ranges = names.read_header(self.header)
        self.assertIn("ADDR_ResourceRomImage", by_value[0x084020DC])
        self.assertEqual(
            {label for label, _, _ in ranges},
            {"the OSOS image", "IRAM", "MMIO", "the RES_ range"},
        )


if __name__ == "__main__":
    unittest.main()
