# SPDX-License-Identifier: GPL-3.0-only
"""OSOS 2.0.5 interfaces shared by RVX and the eApp host."""

import re
import unittest

import symbols


class SdkSymbols(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = symbols.load(symbols.ROOT / "symbols/osos-2.0.5")
        cls.header = symbols.header(cls.data)

    def test_unique_definitions(self):
        names = re.findall(r"^#define (\w+)", self.header, re.M)
        self.assertEqual(len(names), len(set(names)))

    def test_eapp_interfaces(self):
        constants = self.data["constants"]
        interfaces = {
            name.removesuffix("_Count")
            for name in constants
            if name.startswith("GameAPI_") and name.endswith("_Count")
        }
        self.assertEqual(len(interfaces), 11)
        ids = set()
        for name in interfaces:
            self.assertGreater(constants[name + "_Count"], 0)
            ids.add(tuple(constants[f"{name}_Id{i}"] for i in range(4)))
        self.assertEqual(len(ids), len(interfaces))
        self.assertEqual(self.data["offsets"]["GameImageHeader"]["bytes"], 40)

    def test_rvx_linker_addresses(self):
        linker = dict(
            re.findall(r"^(\w+) = (0x\w+);", symbols.linker_script(self.data), re.M)
        )
        addresses = dict(re.findall(r"^#define ADDR_(\w+) (0x\w+)", self.header, re.M))
        self.assertEqual(linker.keys(), addresses.keys())
        for name, value in linker.items():
            thumb = self.data["functions"].get(name, {}).get("thumb", False)
            self.assertEqual(
                int(value, 16), int(addresses[name], 16) | int(thumb), name
            )
