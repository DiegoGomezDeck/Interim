#include "doctest.h"

#include "audio/AudioDAC.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/IOAreaFake.hpp"

#include <vector>


static const int DAC = 0177776;

TEST_CASE("AudioDAC passes reads and writes of the rest of the I/O area through to the devices it decorates") {
  const int            keyboardWord  = 0177034;
  const int            lastIOAddress = 0177777;
  const unsigned short keys          = 0123456;
  const unsigned short joystick      = 0054321;
  IOAreaFake           devices;
  AudioDAC             dac(&devices);
  dac.write(keyboardWord, keys);
  dac.write(lastIOAddress, joystick);
  CHECK(devices.read(keyboardWord) == keys);
  CHECK(dac.read(keyboardWord) == keys);
  CHECK(dac.read(lastIOAddress) == joystick);
}

TEST_CASE("AudioDAC hands each word stored at 177776B, the Digital-Analog Converter, to its AudioSink as a sample, in order, and not to the devices (manual appendix H, ContrAlto 2 AudioDAC)") {
  const unsigned short              midScale  = 0100000;
  const unsigned short              fullScale = 0177777;
  const unsigned short              zero      = 0;
  const std::vector<unsigned short> samples   = {midScale, zero, fullScale, midScale};
  IOAreaFake                        devices;
  AudioSinkSpy                      sink;
  AudioDAC                          dac(&devices);
  dac.connect(&sink);
  for (unsigned short sample : samples) {
    dac.write(DAC, sample);
  }
  CHECK(sink.samples() == samples);
  CHECK(devices.read(DAC) == zero);
}

TEST_CASE("AudioDAC drops the samples stored before an AudioSink is connected, as ContrAlto 2 does with its DAC disabled") {
  const unsigned short              dropped = 0100000;
  const unsigned short              heard   = 0177777;
  const std::vector<unsigned short> samples = {heard};
  IOAreaFake                        devices;
  AudioSinkSpy                      sink;
  AudioDAC                          dac(&devices);
  dac.write(DAC, dropped);
  dac.connect(&sink);
  dac.write(DAC, heard);
  CHECK(sink.samples() == samples);
}

TEST_CASE("AudioDAC leaves the reads of 177776B to the devices it decorates: the converter is written only, and the manual gives 177776B to a joystick too (manual appendix H)") {
  const unsigned short joystick = 0012345;
  IOAreaFake           devices;
  devices.write(DAC, joystick);
  const AudioDAC dac(&devices);
  CHECK(dac.read(DAC) == joystick);
}
