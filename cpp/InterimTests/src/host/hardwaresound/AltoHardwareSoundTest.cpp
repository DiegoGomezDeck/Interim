#include "doctest.h"

#include "Listener.hpp"
#include "hardwaresound/AltoHardwareSound.hpp"
#include "hardwaresound/HardwareWaveforms.hpp"
#include "timing/AltoTiming.hpp"

#include <initializer_list>


static const double FRAME        = 1.0 / 60;
static const double BACKGROUND   = AltoHardwareSound::VOLUME + AltoHardwareSound::BACKGROUND;
static const double SILENT       = -90;
static const int    NO_DISK      = 0;
static const int    ONE_DISK     = 1;
static const int    SEEK_TRACKS  = 26;

static long long cycleAt(double second) {
  return (long long) (second * AltoTiming::CYCLES_PER_SECOND);
}

class PlayedAlto {
private:
  const HardwareWaveforms _waveforms;
  double                  _second;

public:
  AltoHardwareSound sound;
  Listener          listener;

  PlayedAlto() :
    _waveforms(),
    _second(0),
    sound(&_waveforms, AltoVoice(0), Listener::FRAMES_PER_SECOND),
    listener()
  {
  }

  double second() const {
    return _second;
  }

  void run(double seconds, int disks) {
    const double end = _second + seconds;
    while (_second < end - FRAME / 2) {
      _second += FRAME;
      sound.writeNoise(cycleAt(_second), HardwareNoise::RUNNING, disks);
      listener.hear(&sound, FRAME);
    }
  }

  void print(double seconds) {
    const double end = _second + seconds;
    while (_second < end - FRAME / 2) {
      _second += FRAME;
      sound.writeNoise(cycleAt(_second), HardwareNoise::RUNNING, NO_DISK);
      sound.writeNoise(cycleAt(_second), HardwareNoise::PRINTING, 1);
      listener.hear(&sound, FRAME);
    }
  }

  void waitWithoutRunning(double seconds) {
    listener.hear(&sound, seconds);
  }

};

TEST_CASE("AltoHardwareSound is silent until its Alto runs") {
  PlayedAlto alto;
  alto.waitWithoutRunning(0.1);
  CHECK(alto.listener.loudness() < SILENT);
}

TEST_CASE("AltoHardwareSound has the fans of the Alto with the tones and the levels measured on a restored Alto (sounds/README.md), and all of them lower, so that they do not cover the rest") {
  PlayedAlto alto;
  alto.run(2, NO_DISK);
  CHECK(alto.listener.loudestHertz(200, 300, 1) == doctest::Approx(236).epsilon(0.03));
  CHECK(alto.listener.loudnessBetween(125, 250) == doctest::Approx(BACKGROUND - 49.5).epsilon(0.08));
  CHECK(alto.listener.loudnessBetween(1000, 2000) == doctest::Approx(BACKGROUND - 51).epsilon(0.08));
  CHECK(alto.listener.loudnessBetween(4000, 8000) == doctest::Approx(BACKGROUND - 59).epsilon(0.08));
}

TEST_CASE("AltoHardwareSound has the note of a Diablo 31, the 25th harmonic of its 25 turns a second, when the Alto has a pack") {
  PlayedAlto alto;
  alto.run(1, ONE_DISK);
  CHECK(alto.listener.loudestHertz(300, 900, 0.5) == doctest::Approx(625).epsilon(0.01));
}

TEST_CASE("AltoHardwareSound has the note of the Diablo no more than 5 dB over the octaves under it, as the loudest one measured (sounds/README.md)") {
  PlayedAlto alto;
  alto.run(1, ONE_DISK);
  CHECK(alto.listener.loudnessBetween(600, 650) < alto.listener.loudnessBetween(125, 500) + 5);
}

TEST_CASE("AltoHardwareSound without its fans and motors is silent while the disk just spins, and still rattles as the heads move and hears the HyType") {
  PlayedAlto alto;
  alto.sound.hearFansAndMotors(false);
  alto.run(2, ONE_DISK);
  alto.sound.writeNoise(cycleAt(2), HardwareNoise::SEEK, SEEK_TRACKS);
  alto.run(1, ONE_DISK);
  alto.sound.writeNoise(cycleAt(3), HardwareNoise::STRIKE, 1);
  alto.run(1, ONE_DISK);
  CHECK(alto.listener.loudness(1.5, 2) < SILENT);
  CHECK(alto.listener.loudness(2, 2.2) > -50);
  CHECK(alto.listener.loudness(3, 3.1) > -50);
}

TEST_CASE("AltoHardwareSound without its fans and motors still hears the disk brake, gain speed and its heads come down, and then is silent again") {
  PlayedAlto alto;
  alto.sound.hearFansAndMotors(false);
  alto.run(2, ONE_DISK);
  alto.sound.writeNoise(cycleAt(alto.second()), HardwareNoise::SWITCHED_OFF, 0);
  alto.waitWithoutRunning(12);
  alto.run(15, ONE_DISK);
  CHECK(alto.listener.loudness(1.5, 2) < SILENT);
  CHECK(alto.listener.loudness(3, 5) > -50);
  CHECK(alto.listener.loudness(13, 14) < SILENT);
  CHECK(alto.listener.loudness(20, 22) > -50);
  CHECK(alto.listener.loudness(28, 29) < SILENT);
}

TEST_CASE("AltoHardwareSound hears its fans and motors again as before once they are asked for") {
  PlayedAlto alto;
  alto.run(1, ONE_DISK);
  alto.sound.hearFansAndMotors(false);
  alto.run(2, ONE_DISK);
  alto.sound.hearFansAndMotors(true);
  alto.run(3, ONE_DISK);
  CHECK(alto.listener.loudness(5, 6) == doctest::Approx(alto.listener.loudness(0.5, 1)).epsilon(0.03));
}

TEST_CASE("AltoHardwareSound with two Diablo drives is louder than with one") {
  PlayedAlto one;
  PlayedAlto two;
  one.run(1, 1);
  two.run(1, 2);
  CHECK(two.listener.loudness() > one.listener.loudness() + 2);
}

TEST_CASE("AltoHardwareSound rattles as the heads move, and the more the further they go") {
  PlayedAlto still;
  PlayedAlto near;
  PlayedAlto far;
  still.run(1, ONE_DISK);
  near.run(1, ONE_DISK);
  far.run(1, ONE_DISK);
  near.sound.writeNoise(cycleAt(1), HardwareNoise::SEEK, 3);
  far.sound.writeNoise(cycleAt(1), HardwareNoise::SEEK, 100);
  still.run(0.3, ONE_DISK);
  near.run(0.3, ONE_DISK);
  far.run(0.3, ONE_DISK);
  CHECK(near.listener.loudness(1, 1.3) > still.listener.loudness(1, 1.3));
  CHECK(far.listener.loudness(1, 1.3) > near.listener.loudness(1, 1.3) + 1.5);
}

TEST_CASE("AltoHardwareSound rattles in a seek for as long as its drive takes: 100 cylinders are 101 ms in a Diablo 31 and 38 in a Diablo 44, which falls silent sooner") {
  PlayedAlto diablo31;
  PlayedAlto diablo44;
  diablo31.sound.hearFansAndMotors(false);
  diablo44.sound.hearFansAndMotors(false);
  diablo31.run(1, ONE_DISK);
  diablo44.run(1, ONE_DISK);
  diablo31.sound.writeNoise(cycleAt(1), HardwareNoise::SEEK, 100);
  diablo44.sound.writeNoise(cycleAt(1), HardwareNoise::DIABLO_44_SEEK, 100);
  diablo31.run(0.3, ONE_DISK);
  diablo44.run(0.3, ONE_DISK);
  CHECK(diablo44.listener.loudness(1, 1.05) > -50);
  CHECK(diablo44.listener.loudness(1.09, 1.15) < diablo31.listener.loudness(1.09, 1.15) - 10);
}

TEST_CASE("AltoHardwareSound makes no rattle of a seek to the cylinder where the heads already are") {
  PlayedAlto still;
  PlayedAlto seeking;
  still.run(1, ONE_DISK);
  seeking.run(1, ONE_DISK);
  seeking.sound.writeNoise(cycleAt(1), HardwareNoise::SEEK, 0);
  still.run(0.3, ONE_DISK);
  seeking.run(0.3, ONE_DISK);
  CHECK(seeking.listener.loudness(1, 1.3) == still.listener.loudness(1, 1.3));
}

TEST_CASE("AltoHardwareSound keeps the time between two seeks that reach the host together") {
  PlayedAlto alto;
  alto.run(1, NO_DISK);
  const double quiet = alto.listener.loudness(0.9, 1);
  alto.sound.writeNoise(cycleAt(0.99), HardwareNoise::SEEK, SEEK_TRACKS);
  alto.sound.writeNoise(cycleAt(1.11), HardwareNoise::SEEK, SEEK_TRACKS);
  alto.run(0.6, NO_DISK);
  double first  = 0;
  double second = 0;
  for (double at = 1.0; at < 1.5; at += 0.01) {
    const bool sounds = alto.listener.loudness(at, at + 0.02) > quiet + 10;
    if (sounds && first == 0) {
      first = at;
    }
    if (sounds && first != 0 && at > first + 0.07 && second == 0) {
      second = at;
    }
  }
  CHECK(second - first == doctest::Approx(0.12).epsilon(0.1));
}

TEST_CASE("AltoHardwareSound forgets the seeks of the time when nobody listened, as in a browser before the first click, instead of sounding them all together") {
  PlayedAlto   heard;
  PlayedAlto   unheard;
  const double seconds = 20;
  const double between = 0.1;
  heard.sound.writeNoise(cycleAt(seconds), HardwareNoise::SEEK, SEEK_TRACKS);
  for (double at = 0; at < seconds; at += between) {
    unheard.sound.writeNoise(cycleAt(at), HardwareNoise::SEEK, SEEK_TRACKS);
  }
  heard.waitWithoutRunning(0.4);
  unheard.waitWithoutRunning(0.4);
  CHECK(unheard.listener.loudness() < heard.listener.loudness() + 6);
}

TEST_CASE("AltoHardwareSound falls silent when its Alto stops running, as in a pause, and comes back with it at full speed") {
  PlayedAlto alto;
  alto.run(1, ONE_DISK);
  alto.waitWithoutRunning(2);
  alto.run(1, ONE_DISK);
  CHECK(alto.listener.loudness(2, 3) < SILENT);
  CHECK(alto.listener.loudness(3.5, 4) == doctest::Approx(alto.listener.loudness(0.5, 1)).epsilon(0.03));
}

TEST_CASE("AltoHardwareSound of an Alto switched off: the disk brakes 2.7 turns a second every second, until all is silent") {
  PlayedAlto alto;
  alto.run(1, ONE_DISK);
  alto.sound.writeNoise(cycleAt(alto.second()), HardwareNoise::SWITCHED_OFF, 0);
  alto.waitWithoutRunning(12);
  CHECK(alto.listener.loudestHertz(250, 900, 4.95) == doctest::Approx((25 - 2.7 * 4) * 25).epsilon(0.03));
  CHECK(alto.listener.loudness(11, 13) < SILENT);
}

TEST_CASE("AltoHardwareSound of an Alto switched on again: the disk gains speed and then its heads come down in three strikes") {
  PlayedAlto alto;
  alto.sound.writeNoise(0, HardwareNoise::SWITCHED_OFF, 0);
  alto.run(12, ONE_DISK);
  CHECK(alto.listener.loudestHertz(250, 900, 2.8) < 400);
  CHECK(alto.listener.loudestHertz(250, 900, 11) == doctest::Approx(625).epsilon(0.01));
  double loudest   = SILENT;
  double loudestAt = 0;
  for (double at = 0; at < 11.9; at += 0.02) {
    if (alto.listener.loudness(at, at + 0.02) > loudest) {
      loudest   = alto.listener.loudness(at, at + 0.02);
      loudestAt = at;
    }
  }
  CHECK(loudestAt == doctest::Approx(9.1).epsilon(0.05));
}

TEST_CASE("AltoHardwareSound hears the HyType strike") {
  PlayedAlto alto;
  alto.run(1, NO_DISK);
  alto.sound.writeNoise(cycleAt(1), HardwareNoise::STRIKE, 1);
  alto.run(0.5, NO_DISK);
  CHECK(alto.listener.loudness(1, 1.02) > alto.listener.loudness(0.5, 0.7) + 6);
}

TEST_CASE("AltoHardwareSound hears a strike every 16 ms at most, as the HyType, though Interim's types faster") {
  PlayedAlto real;
  PlayedAlto fast;
  real.run(1, NO_DISK);
  fast.run(1, NO_DISK);
  for (int strike = 0; strike < 10; strike++) {
    real.sound.writeNoise(cycleAt(1 + strike * 0.016), HardwareNoise::STRIKE, 1);
  }
  for (int strike = 0; strike < 160; strike++) {
    fast.sound.writeNoise(cycleAt(1 + strike * 0.001), HardwareNoise::STRIKE, 1);
  }
  real.run(0.5, NO_DISK);
  fast.run(0.5, NO_DISK);
  CHECK(fast.listener.loudness(1, 1.4) == doctest::Approx(real.listener.loudness(1, 1.4)).epsilon(0.05));
}

TEST_CASE("AltoHardwareSound has the motors and the air of the Dover while it prints, and not once it has finished (Xerox 7000 manual: the machine reverts to standby)") {
  PlayedAlto alto;
  alto.run(1, NO_DISK);
  alto.print(3);
  alto.run(6, NO_DISK);
  CHECK(alto.listener.loudness(2.5, 4) > alto.listener.loudness(0.5, 1) + 6);
  CHECK(alto.listener.loudness(8, 10) == doctest::Approx(alto.listener.loudness(0.5, 1)).epsilon(0.05));
}

TEST_CASE("AltoHardwareSound knocks twice for each sheet of the Dover, 90 ms apart, as the laser printer of PARC filmed in 1975") {
  PlayedAlto alto;
  alto.print(1);
  alto.sound.writeNoise(cycleAt(1), HardwareNoise::SHEET, 1);
  alto.print(1);
  const double between = alto.listener.loudness(1.07, 1.09);
  CHECK(alto.listener.loudness(1.00, 1.02) > between + 2);
  CHECK(alto.listener.loudness(1.09, 1.11) > between + 2);
  CHECK(alto.listener.loudness(1.09, 1.11) > alto.listener.loudness(0.7, 0.9) + 6);
}

TEST_CASE("AltoHardwareSound without its fans and motors still hears the knocks of the Dover's sheets, over silence") {
  PlayedAlto alto;
  alto.sound.hearFansAndMotors(false);
  alto.print(2);
  alto.sound.writeNoise(cycleAt(2), HardwareNoise::SHEET, 1);
  alto.print(2);
  CHECK(alto.listener.loudness(1.5, 2) < SILENT);
  CHECK(alto.listener.loudness(2, 2.2) > -40);
  CHECK(alto.listener.loudness(3, 4) < SILENT);
}
