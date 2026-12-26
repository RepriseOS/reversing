# SPDX-License-Identifier: GPL-3.0-only
import contextlib
import io
import unittest
from unittest.mock import patch

import symbols


class Verify(unittest.TestCase):
    def verify(self, functions):
        data = {"functions": {"Codec_Init": {"at": 0x08001000}}, "sites": {}}
        output = io.StringIO()
        with (
            patch.object(symbols, "load", return_value=data),
            patch.object(symbols, "load_functions", return_value=functions),
            contextlib.redirect_stdout(output),
        ):
            try:
                symbols.verify(None, None)
            except SystemExit as error:
                return error.code, output.getvalue()
        return 0, output.getvalue()

    def test_exported_function_passes(self):
        code, _ = self.verify({0x08001000: ("Codec_Init", [(0x08001000, 0x08001010)])})
        self.assertEqual(code, 0)

    def test_missing_function_fails(self):
        code, output = self.verify({})
        self.assertEqual(code, 1)
        self.assertIn("Codec_Init: 0x08001000 is not in the exported analysis", output)


if __name__ == "__main__":
    unittest.main()
