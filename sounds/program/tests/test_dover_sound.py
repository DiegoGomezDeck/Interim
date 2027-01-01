import unittest

import numpy

from diablo_sound import FRAMES_PER_SECOND
from dover_sound import Dover


def loudness(samples, start, end):
    return 10 * numpy.log10((samples[int(start * FRAMES_PER_SECOND):int(end * FRAMES_PER_SECOND)] ** 2).mean() + 1e-12)


class DoverTest(unittest.TestCase):
    def setUp(self):
        self.samples = Dover().samples(sheets=3)

    def test_each_sheet_knocks_twice_a_tenth_of_a_second_apart_and_comes_a_second_after_the_one_before(self):
        knocks = Dover().knock_seconds(sheets=2)
        self.assertEqual([round(second, 2) for second in knocks], [1.06, 1.15, 2.06, 2.15])

    def test_the_knocks_are_louder_than_the_motors(self):
        self.assertGreater(loudness(self.samples, 1.06, 1.08), loudness(self.samples, 1.5, 1.9) + 3)

    def test_the_motors_go_on_after_the_last_sheet_and_then_stop(self):
        self.assertAlmostEqual(loudness(self.samples, 8, 9), loudness(self.samples, 1.5, 1.9), delta=1)
        self.assertLess(loudness(self.samples, 13.3, 14), loudness(self.samples, 8, 9) - 20)


if __name__ == '__main__':
    unittest.main()
