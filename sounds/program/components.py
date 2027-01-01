import pathlib

import numpy

from diablo_sound import AltoFans, HeadLoad, Seek, SpinDown, Spindle, SpinUp, mix
from dover_sound import Dover
from hytype_sound import HyType

CYCLES_PER_SECOND = 5882353


def seeks_in(file):
    lines = [map(int, line.split()) for line in pathlib.Path(file).read_text().splitlines()[1:]]
    return [(cycle / CYCLES_PER_SECOND, abs(start - end)) for cycle, start, end in lines]


def components(boot_seeks):
    spin_up = SpinUp(20)
    return {
        'alto-fans': AltoFans().samples(6),
        'disk-air': Spindle().air(6),
        'disk-note': Spindle().tones(6),
        'disk-start': mix(22, [(0, spin_up.samples()), (20, Spindle().samples(2))]),
        'heads-load': mix(2, [(0.5, HeadLoad().samples())]),
        'heads-seek': mix(7.5, [(second, Seek(tracks).samples()) for second, tracks in boot_seeks]),
        'disk-stop': mix(11.3, [(0, Spindle().samples(2)), (2, SpinDown().samples())]),
        'hytype': mix(4.4, [(0.2, HyType(bold=True).samples('COMPUTER AIDED EDITING'))]),
        'dover': Dover().samples(sheets=5),
    }


def at_listening_level(samples):
    return samples * 0.5 / numpy.abs(samples).max()
