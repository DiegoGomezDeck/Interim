import numpy

from diablo_sound import FRAMES_PER_SECOND, shaped_noise


class Dover:
    SHEET_SECONDS = 1.0
    COLD_START_SECONDS = 1.06
    CYCLES_AFTER_THE_LAST_SHEET = 8
    KNOCKS_APART_SECONDS = 0.09
    RING_SECONDS = 0.045
    START_SECONDS = 0.25
    STOP_SECONDS = 0.6
    SILENCE_SECONDS = 2
    AIR_LEVELS = [-31.5, -26, -27.5, -31, -38.5, -47, -56.5]
    KNOCK_LEVELS = [-31, -25, -23.5, -28, -28, -40, -60]

    def knock_seconds(self, sheets):
        fed = [self.COLD_START_SECONDS + sheet * self.SHEET_SECONDS for sheet in range(sheets)]
        return [second + after for second in fed for after in (0, self.KNOCKS_APART_SECONDS)]

    def motor_speed(self, seconds, stop):
        gained = 1 - numpy.exp(-seconds / self.START_SECONDS)
        return gained * numpy.exp(-numpy.maximum(seconds - stop, 0) / self.STOP_SECONDS)

    def samples(self, sheets):
        stop = self.COLD_START_SECONDS + (sheets + self.CYCLES_AFTER_THE_LAST_SHEET) * self.SHEET_SECONDS
        frames = int((stop + self.SILENCE_SECONDS) * FRAMES_PER_SECOND)
        seconds = numpy.arange(frames) / FRAMES_PER_SECOND
        knocking = numpy.zeros(frames)
        for knock in self.knock_seconds(sheets):
            since = seconds - knock
            knocking += numpy.where(since >= 0, numpy.exp(-numpy.maximum(since, 0) / self.RING_SECONDS), 0)
        air = shaped_noise(frames, self.AIR_LEVELS, 3000) * self.motor_speed(seconds, stop) ** 2
        return air + shaped_noise(frames, self.KNOCK_LEVELS, 4000) * knocking
