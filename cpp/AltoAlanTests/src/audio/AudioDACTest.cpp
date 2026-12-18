#include "doctest.h"

#include "audio/AudioDAC.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/CycleClockFake.hpp"
#include "fakes/IOAreaFake.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"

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
  CycleClockFake                    clock;
  AudioSinkSpy                      sink;
  AudioDAC                          dac(&devices);
  dac.connect(&sink, &clock);
  for (unsigned short sample : samples) {
    dac.write(DAC, sample);
  }
  CHECK(sink.samples() == samples);
  CHECK(devices.read(DAC) == zero);
}

TEST_CASE("AudioDAC stamps each sample with the cycle its clock tells at the store, so that a host plays it when the Alto wrote it") {
  const std::vector<long long> cycles = {7, 7, 20};
  IOAreaFake                   devices;
  CycleClockFake               clock;
  AudioSinkSpy                 sink;
  AudioDAC                     dac(&devices);
  dac.connect(&sink, &clock);
  clock.advance(7);
  dac.write(DAC, 0100000);
  dac.write(DAC, 0);
  clock.advance(13);
  dac.write(DAC, 0177777);
  CHECK(sink.cycles() == cycles);
}

TEST_CASE("AudioDAC drops the samples stored before an AudioSink is connected, as ContrAlto 2 does with its DAC disabled") {
  const unsigned short              dropped = 0100000;
  const unsigned short              heard   = 0177777;
  const std::vector<unsigned short> samples = {heard};
  IOAreaFake                        devices;
  CycleClockFake                    clock;
  AudioSinkSpy                      sink;
  AudioDAC                          dac(&devices);
  dac.write(DAC, dropped);
  dac.connect(&sink, &clock);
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

TEST_CASE("AudioDAC between an XMMainMemory and the host's devices: the words the memory stores at 177776B are samples, and the rest of the I/O area still goes to the devices") {
  const int                         keyboardWord = 0177034;
  const unsigned short              sample       = 0123456;
  const unsigned short              keys         = 0054321;
  const std::vector<unsigned short> samples      = {sample};
  IOAreaFake                        devices;
  CycleClockFake                    clock;
  AudioSinkSpy                      sink;
  AudioDAC                          dac(&devices);
  XMMainMemory                      mainMemory(&dac);
  dac.connect(&sink, &clock);
  mainMemory.write(DAC, sample);
  mainMemory.write(keyboardWord, keys);
  CHECK(sink.samples() == samples);
  CHECK(devices.read(keyboardWord) == keys);
}

TEST_CASE("AudioDAC between an XMMainMemory and the host's InputDevices reads 0 at 177776B, as ContrAlto 2 reads its write-only DAC") {
  const unsigned short fullScale = 0177777;
  const unsigned short zero      = 0;
  InputDevices         devices;
  AudioDAC             dac(&devices);
  XMMainMemory         mainMemory(&dac);
  mainMemory.write(DAC, fullScale);
  CHECK(mainMemory.read(DAC) == zero);
}
