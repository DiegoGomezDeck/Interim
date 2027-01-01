import pathlib
import unittest

import numpy

from components import at_listening_level, components, seeks_in

BOOT_SEEKS = pathlib.Path(__file__).parents[1] / 'boot-seeks.txt'


class ComponentsTest(unittest.TestCase):
    def test_every_component_sounds_alone_at_the_same_peak(self):
        sounds = components([(0.1, 20), (0.5, 5)])
        self.assertEqual(list(sounds), ['alto-fans', 'disk-air', 'disk-note', 'disk-start', 'heads-load', 'heads-seek', 'disk-stop', 'hytype', 'dover'])
        for samples in sounds.values():
            self.assertAlmostEqual(numpy.abs(at_listening_level(samples)).max(), 0.5)


class BootSeeksTest(unittest.TestCase):
    def test_a_seek_has_its_second_and_the_tracks_it_crosses(self):
        second, tracks = seeks_in(BOOT_SEEKS)[0]
        self.assertAlmostEqual(second, 0.2166, places=4)
        self.assertEqual(tracks, 26)

    def test_they_all_start_within_the_sound(self):
        seeks = seeks_in(BOOT_SEEKS)
        self.assertEqual(len(seeks), 32)
        self.assertLess(seeks[-1][0], 7.5)


if __name__ == '__main__':
    unittest.main()
