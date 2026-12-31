import pathlib
import tempfile
import unittest

import av
import numpy

from build import write
from diablo_sound import FRAMES_PER_SECOND

SOUNDS = pathlib.Path(__file__).parents[2]


def heard(file):
    with av.open(file) as opened:
        blocks = [frame.to_ndarray()[0] for frame in opened.decode(audio=0)]
        return opened.streams.audio[0], numpy.concatenate(blocks)


class WriteTest(unittest.TestCase):
    def test_what_is_written_is_heard_again(self):
        tone = 0.5 * numpy.sin(2 * numpy.pi * 625 * numpy.arange(FRAMES_PER_SECOND) / FRAMES_PER_SECOND)
        with tempfile.TemporaryDirectory() as folder:
            write(f'{folder}/tone.m4a', tone)
            stream, samples = heard(f'{folder}/tone.m4a')
        spectrum = numpy.abs(numpy.fft.rfft(samples[:FRAMES_PER_SECOND]))
        self.assertEqual((stream.codec_context.name, stream.rate, stream.channels), ('aac', FRAMES_PER_SECOND, 1))
        self.assertAlmostEqual(len(samples) / FRAMES_PER_SECOND, 1, delta=0.05)
        self.assertEqual(spectrum.argmax(), 625)
        self.assertAlmostEqual(numpy.abs(samples).max(), 0.5, delta=0.03)


class READMETest(unittest.TestCase):
    def test_lists_every_sound(self):
        text = (SOUNDS / 'README.md').read_text()
        sounds = sorted(SOUNDS.glob('*.m4a'))
        self.assertEqual(len(sounds), 8)
        for sound in sounds:
            self.assertIn(f']({sound.name})', text)


if __name__ == '__main__':
    unittest.main()
