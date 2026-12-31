import numpy

from diablo_sound import FRAMES_PER_SECOND, shaped_noise


class HyType:
    STRIKES_PER_BOLD_LETTER = 8
    STRIKE_SECONDS = 0.016
    MOVE_SECONDS = 0.029
    SPACE_SECONDS = 0.014
    RING_SECONDS = 0.011
    BAND_LEVELS = [-33, -28, -23, -24, -25, -31, -45]

    def __init__(self, bold):
        self.strikes_per_letter = self.STRIKES_PER_BOLD_LETTER if bold else 1

    def strike_seconds(self, text):
        strikes, second = [], 0
        for letter in text:
            if letter == ' ':
                second += self.SPACE_SECONDS
            else:
                strikes += [second + number * self.STRIKE_SECONDS for number in range(self.strikes_per_letter)]
                second += (self.strikes_per_letter - 1) * self.STRIKE_SECONDS + self.MOVE_SECONDS
        return strikes

    def samples(self, text):
        strikes = self.strike_seconds(text)
        frames = int((strikes[-1] + 0.2) * FRAMES_PER_SECOND)
        seconds = numpy.arange(frames) / FRAMES_PER_SECOND
        ringing = numpy.zeros(frames)
        for strike in strikes:
            since = seconds - strike
            ringing += numpy.where(since >= 0, numpy.exp(-numpy.maximum(since, 0) / self.RING_SECONDS), 0)
        return shaped_noise(frames, self.BAND_LEVELS, 2000) * ringing
