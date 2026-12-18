#include "doctest.h"

#include "screen/ALFont.hpp"
#include "screen/TextImage.hpp"

#include <vector>


static const int            FONTBASE    = 2;
static const int            CODES       = 0400;
static const int            HEIGHT      = 3;
static const unsigned short FIXED_WIDTH = 0;
static const int            EXTENSION   = CODES;
static const int            HD_SHIFT    = 8;

static void pointTo(std::vector<unsigned short>& words, int code, size_t xw) {
  const size_t pointer = (size_t) (FONTBASE + code);
  words[pointer]       = (unsigned short) (xw - pointer);
}

static size_t appendBlock(std::vector<unsigned short>& words, const std::vector<unsigned short>& bitmap, unsigned short xw, int hd) {
  words.insert(words.end(), bitmap.begin(), bitmap.end());
  words.push_back(xw);
  words.push_back((unsigned short) ((hd << HD_SHIFT) | (int) bitmap.size()));
  return words.size() - 2;
}

static unsigned short lastBlockOf(int width) {
  return (unsigned short) (2 * width + 1);
}

static unsigned short extendedBy(int pseudoCharacter) {
  return (unsigned short) (2 * pseudoCharacter);
}

static std::vector<unsigned short> fontWithAWAndBlank() {
  std::vector<unsigned short> words((size_t) (FONTBASE + CODES + 1), 0);
  words[0]           = HEIGHT;
  words[1]           = FIXED_WIDTH;
  const size_t blank = appendBlock(words, {}, lastBlockOf(1), 0);
  for (int code = 0; code < CODES; code++) {
    pointTo(words, code, blank);
  }
  pointTo(words, 'A', appendBlock(words, { 0140000, 0100000 }, lastBlockOf(2), 1));
  pointTo(words, 'W', appendBlock(words, { 0100001 }, extendedBy(EXTENSION), 0));
  pointTo(words, EXTENSION, appendBlock(words, { 0120000 }, lastBlockOf(3), 2));
  return words;
}

TEST_CASE("ALFont reads the height of a line of text from FONTBASE-2 (manual 3, CONVERT: the .AL font format)") {
  const ALFont font(fontWithAWAndBlank());
  CHECK(font.height() == HEIGHT);
}

TEST_CASE("ALFont draws a character from the block its self-relative pointer at FONTBASE+code points to: bitmap above XW, width from XW=2*width+1, HD scan lines skipped from the left byte of XW+1") {
  const ALFont    font(fontWithAWAndBlank());
  const TextImage image = font.imageOf("A");
  CHECK(image.width() == 2);
  CHECK(image.height() == HEIGHT);
  CHECK(image.blackPixels() == 3);
  CHECK_FALSE(image.isBlack(0, 0));
  CHECK(image.isBlack(0, 1));
  CHECK(image.isBlack(1, 1));
  CHECK(image.isBlack(0, 2));
  CHECK_FALSE(image.isBlack(1, 2));
}

TEST_CASE("ALFont draws a character wider than 16 bits as 16 bits of its first block, then the extension at FONTBASE+400B the even XW=2*pseudo-character names") {
  const ALFont    font(fontWithAWAndBlank());
  const TextImage image = font.imageOf("W");
  CHECK(image.width() == 16 + 3);
  CHECK(image.isBlack(0, 0));
  CHECK(image.isBlack(15, 0));
  CHECK(image.isBlack(16, 2));
  CHECK(image.isBlack(18, 2));
  CHECK(image.blackPixels() == 4);
}

TEST_CASE("ALFont draws a text as its characters side by side") {
  const ALFont    font(fontWithAWAndBlank());
  const TextImage image = font.imageOf("A A");
  CHECK(image.width() == 2 + 1 + 2);
  CHECK(image.isBlack(3, 1));
  CHECK(image.blackPixels() == 6);
}
