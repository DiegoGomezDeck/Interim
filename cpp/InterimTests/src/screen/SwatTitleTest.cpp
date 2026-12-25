#include "doctest.h"

#include "display/FrameBuffer.hpp"
#include "screen/SwatTitle.hpp"

#include <string>
#include <vector>


static const int            WORD_BITS = 16;
static const int            LEFT      = 192;
static const int            TOP       = 64;
static const unsigned short WHITE     = 0;
static const unsigned short BLACK     = 0177777;

static const std::vector<std::string> SWAT = {
  "................................",
  "..###...........................",
  ".#...#.................#........",
  ".#...#..#...#...###...####......",
  "..##....#...#......#...#........",
  "....#...#.#.#...####...#........",
  ".#...#..#.#.#..#...#...#........",
  ".#...#...#.#...#...#...#..#....#",
  "..###....#.#....####....##.....#",
  "................................",
  "................................",
  "................................"
};

static unsigned short inkOf(const std::string& row, size_t word) {
  int ink = 0;
  for (const char pixel : row.substr(word * (size_t) WORD_BITS, (size_t) WORD_BITS)) {
    ink = (ink << 1) | (pixel == '#' ? 1 : 0);
  }
  return (unsigned short) ink;
}

static FrameBuffer screenWithSwat(unsigned short paper) {
  FrameBuffer frame;
  for (size_t row = 0; row < SWAT.size(); row++) {
    for (size_t word = 0; word < 2; word++) {
      frame.drawWord(TOP + (int) row, LEFT / WORD_BITS + (int) word, (unsigned short) (inkOf(SWAT[row], word) ^ paper));
    }
  }
  return frame;
}

TEST_CASE("SwatTitle finds the word Swat of the title of Swat, the debugger, white on black in the letters it carries itself, whatever fonts the pack has") {
  CHECK(SwatTitle::isOn(screenWithSwat(BLACK)));
}

TEST_CASE("SwatTitle is not a Swat written black on white, nor a black screen") {
  CHECK_FALSE(SwatTitle::isOn(screenWithSwat(WHITE)));
  CHECK_FALSE(SwatTitle::isOn(FrameBuffer()));
}
