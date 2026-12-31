import unittest

import numpy

from diablo_sound import AltoFans, FRAMES_PER_SECOND, HeadLoad, Seek, SpinDown, Spindle, SpinUp, mix
from hytype_sound import HyType


def level(samples):
    return 20 * numpy.log10(numpy.sqrt(numpy.mean(samples ** 2)))


def loudest_frequency(samples, low, high):
    spectrum = numpy.abs(numpy.fft.rfft(samples * numpy.hanning(len(samples))))
    frequencies = numpy.fft.rfftfreq(len(samples), 1 / FRAMES_PER_SECOND)
    band = (frequencies >= low) & (frequencies < high)
    return frequencies[band][spectrum[band].argmax()]


class SeekTest(unittest.TestCase):
    def test_lasts_what_the_heads_take_and_its_echo(self):
        self.assertAlmostEqual(Seek(1).travel_seconds(), 0.0236, places=4)
        self.assertAlmostEqual(Seek(202).travel_seconds(), 0.1372, places=4)

    def test_is_louder_the_more_tracks_it_crosses(self):
        self.assertLess(level(Seek(1).samples()), level(Seek(15).samples()) - 6)
        self.assertLess(level(Seek(15).samples()), level(Seek(100).samples()))

    def test_no_seek_makes_no_sound(self):
        self.assertEqual(len(Seek(0).samples()), 0)


class SpindleTest(unittest.TestCase):
    def test_sings_at_the_25th_harmonic_of_1500_turns_a_minute(self):
        self.assertAlmostEqual(loudest_frequency(Spindle().samples(2), 500, 800), 625, delta=1)

    def test_can_be_repeated_without_a_jump(self):
        turns = Spindle().samples(1)
        inside = numpy.abs(numpy.diff(turns)).max()
        self.assertLessEqual(abs(turns[0] - turns[-1]), inside)


    def test_is_the_sum_of_its_air_and_its_tones(self):
        spindle = Spindle()
        numpy.testing.assert_allclose(spindle.samples(1), spindle.air(1) + spindle.tones(1))

    def test_its_air_does_not_sing(self):
        spindle = Spindle()
        self.assertLess(level(spindle.air(2)), level(spindle.air(2) + spindle.tones(2)) - 1)


class AltoFansTest(unittest.TestCase):
    def test_do_not_sing_the_note_of_the_disk(self):
        self.assertNotAlmostEqual(loudest_frequency(AltoFans().samples(2), 500, 800), 625, delta=20)

    def test_are_quieter_than_the_disk(self):
        self.assertLess(level(AltoFans().samples(2)), level(Spindle().samples(2)))


class SpinDownTest(unittest.TestCase):
    def test_brakes_steadily_as_measured(self):
        speeds = SpinDown().speeds()
        self.assertAlmostEqual(speeds[int(3.4 * FRAMES_PER_SECOND)] * 25, 14.8 + 1.0, delta=1)
        self.assertAlmostEqual(SpinDown().seconds(), 9.3, delta=0.1)

    def test_ends_in_silence(self):
        samples = SpinDown().samples()
        self.assertLess(level(samples[-FRAMES_PER_SECOND // 4:]), level(samples[:FRAMES_PER_SECOND]) - 30)


class SpinUpTest(unittest.TestCase):
    def test_ends_at_the_speed_of_the_spindle(self):
        tail = SpinUp(6).samples()[-FRAMES_PER_SECOND // 2:]
        self.assertAlmostEqual(loudest_frequency(tail, 500, 800), 625, delta=4)

    def test_gains_speed_as_measured(self):
        speeds = SpinUp(30).speeds() * 25
        for second, turns in {2.8: 13.3, 5.8: 21.0, 7.9: 23.9, 10.4: 26.1}.items():
            self.assertAlmostEqual(speeds[int(second * FRAMES_PER_SECOND)], turns, delta=0.7)

    def test_overshoots_until_the_heads_load(self):
        spin_up = SpinUp(30)
        loading = int(spin_up.heads_load_second() * FRAMES_PER_SECOND)
        self.assertAlmostEqual(spin_up.speeds()[loading] * 25, 29.3, delta=0.3)
        self.assertAlmostEqual(spin_up.speeds()[-1], 1, places=2)

    def test_starts_from_silence(self):
        samples = SpinUp(6).samples()
        self.assertLess(level(samples[:FRAMES_PER_SECOND // 4]), level(samples[-FRAMES_PER_SECOND:]) - 15)


class HeadLoadTest(unittest.TestCase):
    def test_strikes_three_times(self):
        samples = numpy.abs(HeadLoad().samples())
        for second in HeadLoad.STRIKES:
            frame = int(second * FRAMES_PER_SECOND)
            before = samples[max(0, frame - 400):frame]
            self.assertGreater(samples[frame:frame + 400].max(), 2 * (before.max() if len(before) else 0))


class HyTypeTest(unittest.TestCase):
    def test_strikes_a_bold_letter_eight_times_and_a_plain_one_once(self):
        self.assertEqual(len(HyType(bold=True).strike_seconds('A')), 8)
        self.assertEqual(len(HyType(bold=False).strike_seconds('A')), 1)

    def test_bold_letters_follow_each_other_as_in_the_film(self):
        strikes = HyType(bold=True).strike_seconds('COMPUTER AIDED ED')
        self.assertEqual(len(strikes), 15 * 8)
        self.assertAlmostEqual(strikes[8] - strikes[0], 0.141, places=3)
        self.assertAlmostEqual(strikes[13 * 8], 383.649 - 381.784, delta=0.03)

    def test_a_space_moves_without_striking(self):
        self.assertEqual(len(HyType(bold=False).strike_seconds('A B')), 2)


class MixTest(unittest.TestCase):
    def test_adds_each_sound_at_its_second(self):
        mixed = mix(1, [(0.5, numpy.ones(10)), (0.5, numpy.ones(10))])
        half = FRAMES_PER_SECOND // 2
        self.assertEqual(len(mixed), FRAMES_PER_SECOND)
        self.assertEqual(mixed[half - 1], 0)
        self.assertEqual(mixed[half], 2)


if __name__ == '__main__':
    unittest.main()
