"""Tests der Auswertefunktionen:  python -m unittest discover tests"""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))

from analyze import moving_average, share_above  # noqa: E402


class TestAnalyze(unittest.TestCase):
    def test_moving_average(self):
        self.assertEqual(moving_average([2, 4, 6, 8], 2), [2, 3, 5, 7])

    def test_moving_average_short_input(self):
        self.assertEqual(moving_average([10], 12), [10])

    def test_share_above(self):
        self.assertEqual(share_above([900, 1000, 1100, 1200], 1000), 50.0)
        self.assertEqual(share_above([], 1000), 0.0)


if __name__ == "__main__":
    unittest.main()
