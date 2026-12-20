#include "doctest.h"

#include "display/FrameBuffer.hpp"
#include "screen/ALFont.hpp"
#include "screen/ScreenText.hpp"

#include <vector>


static const int            FONTBASE = 2;
static const int            CODES    = 0400;
static const int            HEIGHT   = 2;
static const unsigned short WHITE    = 0;
static const unsigned short BLACK    = 0177777;

static void pointTo(std::vector<unsigned short>& words, int code, size_t xw) {
  const size_t pointer = (size_t) (FONTBASE + code);
  words[pointer]       = (unsigned short) (xw - pointer);
}

static size_t appendBlock(std::vector<unsigned short>& words, const std::vector<unsigned short>& bitmap, int width) {
  words.insert(words.end(), bitmap.begin(), bitmap.end());
  words.push_back((unsigned short) (2 * width + 1));
  words.push_back((unsigned short) bitmap.size());
  return words.size() - 2;
}

static ALFont fontWithIAndL() {
  std::vector<unsigned short> words((size_t) (FONTBASE + CODES), 0);
  words[0]           = HEIGHT;
  const size_t blank = appendBlock(words, {}, 1);
  for (int code = 0; code < CODES; code++) {
    pointTo(words, code, blank);
  }
  pointTo(words, 'I', appendBlock(words, { 0100000, 0100000 }, 2));
  pointTo(words, 'L', appendBlock(words, { 0100000, 0140000 }, 3));
  return ALFont(words);
}

static void fill(FrameBuffer& frame, unsigned short paper) {
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    for (int word = 0; word < FrameBuffer::SCANLINE_WORDS; word++) {
      frame.drawWord(scanline, word, paper);
    }
  }
}

static FrameBuffer whiteScreenWithIL(int scanline) {
  FrameBuffer frame;
  fill(frame, WHITE);
  frame.drawWord(scanline, 1, 0002400);
  frame.drawWord(scanline + 1, 1, 0002600);
  return frame;
}

TEST_CASE("ScreenText finds a text drawn black on white in its font anywhere on the screen, at any bit of a word") {
  const ALFont      font  = fontWithIAndL();
  const FrameBuffer frame = whiteScreenWithIL(500);
  const ScreenText  screen(frame, font);
  CHECK(screen.shows("IL"));
  CHECK(screen.shows("I"));
  CHECK(screen.shows("L"));
}

TEST_CASE("ScreenText does not find a text whose pixels differ in any way, including the white around each character") {
  const ALFont      font  = fontWithIAndL();
  const FrameBuffer frame = whiteScreenWithIL(500);
  const ScreenText  screen(frame, font);
  CHECK_FALSE(screen.shows("LI"));
  CHECK_FALSE(screen.shows("II"));
  CHECK_FALSE(screen.shows("ILL"));
}

TEST_CASE("ScreenText finds a text drawn white on black, as DMT shows its statistics, when asked for the inverse") {
  const ALFont font = fontWithIAndL();
  FrameBuffer  frame;
  fill(frame, BLACK);
  frame.drawWord(10, 0, 0137777);
  frame.drawWord(11, 0, 0137777);
  const ScreenText screen(frame, font);
  CHECK(screen.showsInverse("I"));
}

TEST_CASE("ScreenText does not take a text drawn black on white for its inverse") {
  const ALFont      font  = fontWithIAndL();
  const FrameBuffer frame = whiteScreenWithIL(500);
  const ScreenText  screen(frame, font);
  CHECK_FALSE(screen.showsInverse("IL"));
}

TEST_CASE("ScreenText finds nothing on a blank screen, not even a text of blank characters") {
  const ALFont font = fontWithIAndL();
  FrameBuffer  frame;
  fill(frame, WHITE);
  const ScreenText screen(frame, font);
  CHECK_FALSE(screen.shows("I"));
  CHECK_FALSE(screen.shows("  "));
}

static FrameBuffer whiteScreenWithIThenL(int iScanline, int lScanline) {
  FrameBuffer frame;
  fill(frame, WHITE);
  frame.drawWord(iScanline, 1, 0002000);
  frame.drawWord(iScanline + 1, 1, 0002000);
  frame.drawWord(lScanline, 5, 0002000);
  frame.drawWord(lScanline + 1, 5, 0003000);
  return frame;
}

TEST_CASE("ScreenText finds a field, a label with its value further along the same line, as OrbitTest shows \"Passes\" and \"1.\" columns apart") {
  const ALFont      font  = fontWithIAndL();
  const FrameBuffer frame = whiteScreenWithIThenL(500, 500);
  const ScreenText  screen(frame, font);
  CHECK(screen.showsField("I", "L"));
  CHECK_FALSE(screen.showsField("L", "I"));
}

TEST_CASE("ScreenText does not take a value on another line for a label's") {
  const ALFont      font  = fontWithIAndL();
  const FrameBuffer frame = whiteScreenWithIThenL(500, 520);
  const ScreenText  screen(frame, font);
  CHECK_FALSE(screen.showsField("I", "L"));
}
