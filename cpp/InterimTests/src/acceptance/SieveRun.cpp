#include "SieveRun.hpp"

#include "words/Word16.hpp"

#include <bitset>
#include <numeric>


static const int            REPORT       = 01000;
static const int            PASS_COUNT   = REPORT + 1;
static const int            SIEVE        = 0100000 - SieveRun::SIEVE_WORDS;
static const unsigned short LEFTMOST_BIT = 0100000;

SieveRun::SieveRun(const PROMImages* proms) :
  MicrocodeRun(proms, REPORT)
{
}

int SieveRun::passCount() const {
  return wordAt(PASS_COUNT);
}

void SieveRun::runUntilPassCount(int passes) {
  while (passCount() != passes) {
    run(FEW_CYCLES);
  }
}

std::vector<unsigned short> SieveRun::sieve() const {
  std::vector<unsigned short> words;
  for (int word = 0; word < SIEVE_WORDS; word++) {
    words.push_back(wordAt(SIEVE + word));
  }
  return words;
}

std::vector<unsigned short> SieveRun::screen() const {
  std::vector<unsigned short> words;
  for (int word = 0; word < SCREEN_WORDS; word++) {
    words.push_back(frameBuffer().word(word / FrameBuffer::SCANLINE_WORDS, word % FrameBuffer::SCANLINE_WORDS));
  }
  return words;
}

bool SieveRun::isWithin(const std::vector<unsigned short>& some, const std::vector<unsigned short>& others) {
  for (size_t word = 0; word < SCREEN_WORDS; word++) {
    if ((some[word] & ~others[word]) != 0) {
      return false;
    }
  }
  return true;
}

bool SieveRun::drawsWhatTheSieveHoldsInAFrame() {
  const std::vector<unsigned short> before = sieve();
  run(FRAME_CYCLES);
  const std::vector<unsigned short> after    = sieve();
  const bool                        wasClear = !isWithin(before, after);
  return wasClear || (isWithin(before, screen()) && isWithin(screen(), after));
}

std::vector<unsigned short> SieveRun::referenceSieve() {
  std::vector<bool> isComposite((size_t) NUMBERS, false);
  isComposite[1] = true;
  for (int factor = 2; factor < NUMBERS; factor++) {
    for (int multiple = 2 * factor; multiple < NUMBERS; multiple += factor) {
      isComposite[(size_t) multiple] = true;
    }
  }
  std::vector<unsigned short> words((size_t) SIEVE_WORDS, 0);
  for (int number = 1; number < NUMBERS; number += 2) {
    if (isComposite[(size_t) number]) {
      const int bit = number / 2;
      words[(size_t) (bit / Word16::BITS)] |= Word16::shiftRight(LEFTMOST_BIT, bit % Word16::BITS);
    }
  }
  return words;
}

int SieveRun::primesIn(const std::vector<unsigned short>& sieve) {
  const int two = 1;
  return std::accumulate(sieve.begin(), sieve.end(), two, [](int primes, unsigned short word) {
    return primes + Word16::BITS - (int) std::bitset<16>(word).count();
  });
}
