import unittest
from main import cpp, python_divide


class DivisionTests(unittest.TestCase):
    def check(self, x, k, expected):
        for fn in (cpp, python_divide):
            original = x.copy()
            y, seconds = fn(x, k, 3)
            self.assertEqual(y, expected)
            self.assertEqual(x, original)
            self.assertGreaterEqual(seconds, 0)

    def test_fraction(self):
        self.check([6., -3., 0., 1.5], 3., [2., -1., 0., 0.5])

    def test_negative(self):
        self.check([-2., 3.], -0.5, [4., -6.])

    def test_empty(self):
        self.check([], 2., [])

    def test_zero(self):
        for fn in (cpp, python_divide):
            for k in (0., -0.):
                self.assertRaises(ZeroDivisionError, fn, [1.], k)

    def test_nonfinite(self):
        for fn in (cpp, python_divide):
            for k in (float('nan'), float('inf'), -float('inf')):
                self.assertRaises(ValueError, fn, [1.], k)

    def test_invalid_repeats(self):
        for fn in (cpp, python_divide):
            for n in (0, -1, 2**31):
                self.assertRaises(ValueError, fn, [1.], 2., n)


if __name__ == '__main__':
    unittest.main()
