import pathlib
import sys

import av
import numpy

from components import at_listening_level, components, seeks_in
from diablo_sound import FRAMES_PER_SECOND

BITS_PER_SECOND = 128000


def write(file, samples):
    with av.open(file, 'w') as output:
        stream = output.add_stream('aac', rate=FRAMES_PER_SECOND, layout='mono')
        stream.codec_context.bit_rate = BITS_PER_SECOND
        frame = av.AudioFrame.from_ndarray(samples.astype(numpy.float32)[numpy.newaxis], format='fltp', layout='mono')
        frame.sample_rate = FRAMES_PER_SECOND
        output.mux(stream.encode(frame))
        output.mux(stream.encode())


def build(folder):
    boot_seeks = seeks_in(pathlib.Path(__file__).parent / 'boot-seeks.txt')
    for name, samples in components(boot_seeks).items():
        write(f'{folder}/{name}.m4a', at_listening_level(samples))


if __name__ == '__main__':
    build(sys.argv[1])
