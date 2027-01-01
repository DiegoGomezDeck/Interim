#include "doctest.h"

#include "audio/Loudspeaker.hpp"
#include "fakes/AudioSinkSpy.hpp"

#include <vector>


static const unsigned short AT_REST = 0100000;
static const unsigned short PUSHED  = Loudspeaker::PUSHED;

TEST_CASE("Loudspeaker turns the square wave a program makes on UTILOUT[9], as Pinball does with 100B and 0, into samples: pushed while the bit is 1, at rest while it is 0, each at its cycle") {
  const std::vector<long long>      cycles  = {1000, 4300, 7600};
  const std::vector<unsigned short> samples = {PUSHED, AT_REST, PUSHED};
  AudioSinkSpy                      sink;
  Loudspeaker                       loudspeaker;
  loudspeaker.connect(&sink);
  loudspeaker.outputLatched(1000, 0100);
  loudspeaker.outputLatched(4300, 0);
  loudspeaker.outputLatched(7600, 0100);
  CHECK(sink.samples() == samples);
  CHECK(sink.cycles() == cycles);
}

TEST_CASE("Loudspeaker hears a program that sets all the bits, as Laurel's PlayNote does with 177777B and 0, and not one that never sets bit 9") {
  const std::vector<unsigned short> samples = {PUSHED, AT_REST};
  AudioSinkSpy                      sink;
  Loudspeaker                       loudspeaker;
  loudspeaker.connect(&sink);
  loudspeaker.outputLatched(10, 0177677);
  loudspeaker.outputLatched(20, 0177777);
  loudspeaker.outputLatched(30, 0177677);
  CHECK(sink.samples() == samples);
}

TEST_CASE("Loudspeaker gives no sample for a word that leaves its bit as it was, as those Laurel stores over and over through a rest") {
  const std::vector<long long> cycles = {30, 60};
  AudioSinkSpy                 sink;
  Loudspeaker                  loudspeaker;
  loudspeaker.connect(&sink);
  loudspeaker.outputLatched(10, 0);
  loudspeaker.outputLatched(20, 0);
  loudspeaker.outputLatched(30, 0100);
  loudspeaker.outputLatched(40, 0100);
  loudspeaker.outputLatched(60, 0);
  CHECK(sink.cycles() == cycles);
}

TEST_CASE("Loudspeaker is heard only through the sink it is connected to last, and through none before") {
  const std::vector<long long> first  = {20};
  const std::vector<long long> second = {30};
  AudioSinkSpy                 firstSink;
  AudioSinkSpy                 secondSink;
  Loudspeaker                  loudspeaker;
  loudspeaker.outputLatched(10, 0100);
  loudspeaker.connect(&firstSink);
  loudspeaker.outputLatched(20, 0);
  loudspeaker.connect(&secondSink);
  loudspeaker.outputLatched(30, 0100);
  CHECK(firstSink.cycles() == first);
  CHECK(secondSink.cycles() == second);
}

TEST_CASE("Loudspeaker only listens to the utility port: it drives none of its input lines") {
  Loudspeaker loudspeaker;
  CHECK(loudspeaker.inputLines(0) == 0177777);
}
