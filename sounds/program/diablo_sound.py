import numpy

FRAMES_PER_SECOND = 44100
BAND_EDGES = [125, 250, 500, 1000, 2000, 4000, 8000, 11000]


def decibels(value):
    return 10 ** (value / 20)


def shaped_noise(frames, band_levels, seed):
    spectrum = numpy.fft.rfft(numpy.random.default_rng(seed).standard_normal(frames))
    frequencies = numpy.fft.rfftfreq(frames, 1 / FRAMES_PER_SECOND)
    centres = [(low * high) ** 0.5 for low, high in zip(BAND_EDGES, BAND_EDGES[1:])]
    densities = [level - 10 * numpy.log10(high - low) for level, low, high in zip(band_levels, BAND_EDGES, BAND_EDGES[1:])]
    audible = (frequencies >= BAND_EDGES[0]) & (frequencies < BAND_EDGES[-1])
    gains = numpy.zeros(len(frequencies))
    gains[audible] = decibels(numpy.interp(numpy.log(frequencies[audible]), numpy.log(centres), densities))
    return numpy.fft.irfft(spectrum * gains, frames) * (FRAMES_PER_SECOND / 2) ** 0.5


class Seek:
    BAND_LEVELS = [-46, -35, -33, -33, -36, -41, -50]
    LOUDEST_MEASURED_TRACKS = 26
    ECHO_SECONDS = 0.022

    def __init__(self, tracks):
        self.tracks = tracks

    def travel_seconds(self):
        return 0.015 + 0.0086 * self.tracks ** 0.5

    def loudness(self):
        return min(1.4, (self.tracks / self.LOUDEST_MEASURED_TRACKS) ** 0.5)

    def samples(self):
        if self.tracks == 0:
            return numpy.zeros(0)
        seconds = numpy.arange(int((self.travel_seconds() + 5 * self.ECHO_SECONDS) * FRAMES_PER_SECOND)) / FRAMES_PER_SECOND
        travel = self.travel_seconds()
        moving = numpy.sin(numpy.pi / 2 * numpy.minimum(seconds / (travel * 0.6), 1)) ** 2
        dying = numpy.exp(-numpy.maximum(seconds - travel * 0.6, 0) / self.ECHO_SECONDS)
        return shaped_noise(len(seconds), self.BAND_LEVELS, self.tracks) * moving * dying * self.loudness() * 1.1


def singing(tones, turns):
    return sum(decibels(level) * 2 ** 0.5 * numpy.sin(2 * numpy.pi * harmonic * turns) for harmonic, level in tones.items())


class AltoFans:
    TONES = {118: -52, 236: -52, 554: -56, 683: -60, 1092: -60}
    BAND_LEVELS = [-53, -47, -47, -51, -53, -59, -65]

    def samples(self, seconds):
        frames = int(seconds * FRAMES_PER_SECOND)
        return singing(self.TONES, numpy.arange(frames) / FRAMES_PER_SECOND) + shaped_noise(frames, self.BAND_LEVELS, 1000)


class Spindle:
    TURNS_PER_SECOND = 25
    TONES = {25: -38, 43: -48, 47: -50, 100: -54, 117: -56, 150: -54}
    BAND_LEVELS = [-52, -44, -42, -48, -49, -55, -63]

    def tones(self, seconds):
        return singing(self.TONES, numpy.arange(int(seconds * FRAMES_PER_SECOND)) / FRAMES_PER_SECOND * self.TURNS_PER_SECOND)

    def air(self, seconds):
        return shaped_noise(int(seconds * FRAMES_PER_SECOND), self.BAND_LEVELS, 0)

    def samples(self, seconds):
        return self.tones(seconds) + self.air(seconds)

    def at_speeds(self, speeds):
        turns = numpy.cumsum(speeds) * self.TURNS_PER_SECOND / FRAMES_PER_SECOND
        return (singing(self.TONES, turns) + self.air(len(speeds) / FRAMES_PER_SECOND)) * speeds ** 2


class SpinUp:
    FASTEST = 29.3 / Spindle.TURNS_PER_SECOND
    GAINING_SECONDS = 4.7
    SLOWING_SECONDS = 5

    def __init__(self, seconds):
        self.seconds = seconds

    def heads_load_second(self):
        return self.seconds - self.SLOWING_SECONDS - 0.5

    def speeds(self):
        seconds = numpy.arange(int(self.seconds * FRAMES_PER_SECOND)) / FRAMES_PER_SECOND
        gaining = self.FASTEST * (1 - numpy.exp(-seconds / self.GAINING_SECONDS))
        braking = numpy.clip((seconds - self.heads_load_second()) / self.SLOWING_SECONDS, 0, 1)
        return gaining + (1 - gaining) * braking

    def samples(self):
        return Spindle().at_speeds(self.speeds())


class SpinDown:
    TURNS_LOST_PER_SECOND = 2.7

    def seconds(self):
        return Spindle.TURNS_PER_SECOND / self.TURNS_LOST_PER_SECOND

    def speeds(self):
        return numpy.linspace(1, 0, int(self.seconds() * FRAMES_PER_SECOND))

    def samples(self):
        return Spindle().at_speeds(self.speeds())


class HeadLoad:
    STRIKES = {0.0: -4, 0.09: 0, 0.342: -6}
    BAND_LEVELS = [-46, -34, -30, -33, -28, -25, -29]
    RING_SECONDS = 0.035

    def samples(self):
        frames = int(0.6 * FRAMES_PER_SECOND)
        seconds = numpy.arange(frames) / FRAMES_PER_SECOND
        strikes = numpy.zeros(frames)
        for number, (second, level) in enumerate(self.STRIKES.items()):
            since = seconds - second
            strikes += numpy.where(since >= 0, numpy.exp(-numpy.maximum(since, 0) / self.RING_SECONDS), 0) * decibels(level) * shaped_noise(frames, self.BAND_LEVELS, number)
        return strikes * 1.8


def mix(seconds, sounds):
    mixed = numpy.zeros(int(seconds * FRAMES_PER_SECOND))
    for second, samples in sounds:
        start = int(second * FRAMES_PER_SECOND)
        end = min(len(mixed), start + len(samples))
        mixed[start:end] += samples[:end - start]
    return mixed
