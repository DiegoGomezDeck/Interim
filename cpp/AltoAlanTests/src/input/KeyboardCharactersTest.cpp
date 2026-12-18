#include "doctest.h"

#include "input/AltoKey.hpp"
#include "input/Keyboard.hpp"
#include "input/KeyboardCharacters.hpp"


static const int FIRST_PRINTABLE = 040;
static const int LAST_PRINTABLE  = 0176;
static const int TAB             = 011;
static const int LINE_FEED       = 012;
static const int CARRIAGE_RETURN = 015;
static const int DEL             = 0177;
static const int ASCII_END       = 0200;

static const int NORMAL_CODES[Keyboard::KEY_COUNT] = {
  065,  064,  066,  0145, 067,  0144, 0165, 0166, 060,  0153, 055,  0160, 057,  0134, 012,  010,
  063,  062,  0167, 0161, 0163, 0141, 071,  0151, 0170, 0157, 0154, 054,  047,  0135, 0,    0,
  061,  033,  011,  0146, 0,    0143, 0152, 0142, 0172, 0,    056,  073,  015,  0137, 0177,
  0162, 0164, 0147, 0171, 0150, 070,  0156, 0155, 0,    040,  0133, 075,  0,    0
};

static const int SHIFT_CODES[Keyboard::KEY_COUNT] = {
  045,  044,  0176, 0105, 046,  0104, 0125, 0126, 051,  0113, 030,  0120, 077,  0174, 0140, 010,
  043,  0100, 0127, 0121, 0123, 0101, 050,  0111, 0130, 0117, 0114, 074,  042,  0175, 0,    0,
  041,  033,  011,  0106, 0,    0103, 0112, 0102, 0132, 0,    076,  072,  015,  0136, 0177,
  0122, 0124, 0107, 0131, 0110, 052,  0116, 0115, 0,    040,  0173, 053,  0,    0
};

static int codeTypedBy(const KeyboardCharacters& characters, int character) {
  const int key = (int) characters.keyOf(character);
  return characters.isShifted(character) ? SHIFT_CODES[key] : NORMAL_CODES[key];
}

TEST_CASE("KeyboardCharacters types every printable ASCII character, 040 to 176, with the key, shifted or not, that the Alto OS keyboard handler turns into that character (KeyStreamsA.asm kbTransitionTable, in manual figure 6 order)") {
  const KeyboardCharacters characters;
  for (int character = FIRST_PRINTABLE; character <= LAST_PRINTABLE; character++) {
    CAPTURE(character);
    REQUIRE(characters.isTypable(character));
    CHECK(codeTypedBy(characters, character) == character);
  }
}

TEST_CASE("KeyboardCharacters types a letter's lower case unshifted and its upper case shifted, as the Alto OS reads LOCK and the shift keys live") {
  const KeyboardCharacters characters;
  CHECK(characters.keyOf('a') == AltoKey::A);
  CHECK_FALSE(characters.isShifted('a'));
  CHECK(characters.keyOf('A') == AltoKey::A);
  CHECK(characters.isShifted('A'));
  CHECK_FALSE(characters.isShifted(' '));
}

TEST_CASE("KeyboardCharacters types the Alto's own characters on the shared keys: _ with the arrow key, ^ shifted, ` with shifted LF, = and + with the + key") {
  const KeyboardCharacters characters;
  CHECK(characters.keyOf('_') == AltoKey::ARROW);
  CHECK_FALSE(characters.isShifted('_'));
  CHECK(characters.keyOf('^') == AltoKey::ARROW);
  CHECK(characters.isShifted('^'));
  CHECK(characters.keyOf('`') == AltoKey::LF);
  CHECK(characters.isShifted('`'));
  CHECK(characters.keyOf('=') == AltoKey::PLUS);
  CHECK_FALSE(characters.isShifted('='));
  CHECK(characters.keyOf('+') == AltoKey::PLUS);
  CHECK(characters.isShifted('+'));
}

TEST_CASE("KeyboardCharacters types a carriage return and a line feed with RETURN and a tab with TAB, unshifted, as a text's line ends and tabs") {
  const KeyboardCharacters characters;
  const int                typed[] = { CARRIAGE_RETURN, LINE_FEED, TAB };
  const AltoKey            keys[]  = { AltoKey::RETURN, AltoKey::RETURN, AltoKey::TAB };
  for (int index = 0; index < 3; index++) {
    CAPTURE(typed[index]);
    REQUIRE(characters.isTypable(typed[index]));
    CHECK(characters.keyOf(typed[index]) == keys[index]);
    CHECK_FALSE(characters.isShifted(typed[index]));
  }
}

TEST_CASE("KeyboardCharacters types no other character: the other control characters, DEL, and every code outside ASCII") {
  const KeyboardCharacters characters;
  for (int character = 0; character < FIRST_PRINTABLE; character++) {
    CAPTURE(character);
    const bool lineEndOrTab = character == TAB || character == LINE_FEED || character == CARRIAGE_RETURN;
    CHECK(characters.isTypable(character) == lineEndOrTab);
  }
  CHECK_FALSE(characters.isTypable(DEL));
  CHECK_FALSE(characters.isTypable(ASCII_END));
  CHECK_FALSE(characters.isTypable(0377));
  CHECK_FALSE(characters.isTypable(-1));
  CHECK_FALSE(characters.isTypable(0x20AC));
}
