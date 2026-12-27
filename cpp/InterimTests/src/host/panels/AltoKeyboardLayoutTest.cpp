#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/AltoKeyboardLayout.hpp"

#include <set>
#include <string>
#include <vector>


using Keys = std::vector<AltoKey>;

static const int      ALTO_KEYS = 61;
static const PageRect KEYBOARD(0, 0, 680, 204);

static Keys rowOf(int row) {
  Keys keys;
  for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
    if (keyCap.row == row) {
      keys.push_back(keyCap.key);
    }
  }
  return keys;
}

TEST_CASE("AltoKeyboardLayout has a keycap for each of the 61 keys of the Microswitch keyboard, the blank ones too") {
  std::set<int> keys;
  for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
    keys.insert(static_cast<int>(keyCap.key));
  }
  CHECK(AltoKeyboardLayout::keyCaps().size() == ALTO_KEYS);
  CHECK(keys.size() == ALTO_KEYS);
  CHECK(*keys.begin() == 0);
  CHECK(*keys.rbegin() == ALTO_KEYS - 1);
}

static std::string labelOf(AltoKey key) {
  for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
    if (keyCap.key == key) {
      return keyCap.label;
    }
  }
  return "no keycap";
}

static double widthOf(AltoKey key) {
  for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
    if (keyCap.key == key) {
      return keyCap.width;
    }
  }
  return 0;
}

static Keys specialKeys() {
  Keys keys;
  for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
    if (keyCap.isSpecial()) {
      keys.push_back(keyCap.key);
    }
  }
  return keys;
}

TEST_CASE("AltoKeyCap tells the special keys, the blank ones too, from the ones that print a character and the space bar") {
  CHECK(specialKeys() == Keys{
    AltoKey::ESC, AltoKey::LF, AltoKey::DEL, AltoKey::TAB, AltoKey::BS, AltoKey::BLANK_TOP, AltoKey::CTRL,
    AltoKey::RETURN, AltoKey::BLANK_MIDDLE, AltoKey::LOCK, AltoKey::SHIFT_LEFT, AltoKey::SHIFT_RIGHT, AltoKey::BLANK_BOTTOM
  });
}

TEST_CASE("AltoKeyboardLayout puts ESC, the digits, -, =, \\, LF and DEL in the top row, from left to right") {
  CHECK(rowOf(0) == Keys{
    AltoKey::ESC, AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::DIGIT_3, AltoKey::DIGIT_4, AltoKey::DIGIT_5,
    AltoKey::DIGIT_6, AltoKey::DIGIT_7, AltoKey::DIGIT_8, AltoKey::DIGIT_9, AltoKey::DIGIT_0, AltoKey::MINUS,
    AltoKey::PLUS, AltoKey::BACKSLASH, AltoKey::LF, AltoKey::DEL
  });
}

TEST_CASE("AltoKeyboardLayout puts TAB, Q to P, [, ], the arrow, BS and the top blank key in the second row") {
  CHECK(rowOf(1) == Keys{
    AltoKey::TAB, AltoKey::Q, AltoKey::W, AltoKey::E, AltoKey::R, AltoKey::T, AltoKey::Y, AltoKey::U, AltoKey::I,
    AltoKey::O, AltoKey::P, AltoKey::LEFT_BRACKET, AltoKey::RIGHT_BRACKET, AltoKey::ARROW, AltoKey::BS,
    AltoKey::BLANK_TOP
  });
}

TEST_CASE("AltoKeyboardLayout puts CTRL, A to L, ;, ', RETURN and the middle blank key in the third row") {
  CHECK(rowOf(2) == Keys{
    AltoKey::CTRL, AltoKey::A, AltoKey::S, AltoKey::D, AltoKey::F, AltoKey::G, AltoKey::H, AltoKey::J, AltoKey::K,
    AltoKey::L, AltoKey::SEMICOLON, AltoKey::QUOTE, AltoKey::RETURN, AltoKey::BLANK_MIDDLE
  });
}

TEST_CASE("AltoKeyboardLayout puts LOCK, the shifts around Z to / and the bottom blank key right of the right shift in the fourth row") {
  CHECK(rowOf(3) == Keys{
    AltoKey::LOCK, AltoKey::SHIFT_LEFT, AltoKey::Z, AltoKey::X, AltoKey::C, AltoKey::V, AltoKey::B, AltoKey::N,
    AltoKey::M, AltoKey::COMMA, AltoKey::PERIOD, AltoKey::SLASH, AltoKey::SHIFT_RIGHT, AltoKey::BLANK_BOTTOM
  });
}

TEST_CASE("AltoKeyboardLayout puts the space bar alone in the bottom row") {
  CHECK(rowOf(4) == Keys{ AltoKey::SPACE });
}

TEST_CASE("AltoKeyboardLayout keeps the keys of a row apart and within the width of the keyboard") {
  for (int row = 0; row < AltoKeyboardLayout::ROWS; row++) {
    double right = 0;
    for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
      if (keyCap.row == row) {
        CHECK(keyCap.column >= right);
        right = keyCap.column + keyCap.width;
      }
    }
    CHECK(right <= doctest::Approx(AltoKeyboardLayout::COLUMNS));
  }
}

TEST_CASE("AltoKeyboardLayout shifts the rows sideways as the Alto I keyboard Xerox's KeyTest draws") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.frameOf(AltoKey::ESC).minX() == doctest::Approx(43));
  CHECK(layout.frameOf(AltoKey::TAB).minX() == doctest::Approx(17));
  CHECK(layout.frameOf(AltoKey::CTRL).minX() == doctest::Approx(30));
  CHECK(layout.frameOf(AltoKey::LOCK).minX() == doctest::Approx(4));
  CHECK(layout.frameOf(AltoKey::SPACE).minX() == doctest::Approx(147));
}

TEST_CASE("AltoKeyboardLayout makes TAB, CTRL, RETURN and the shifts two keys wide and the space bar nine") {
  for (const AltoKey key : { AltoKey::TAB, AltoKey::CTRL, AltoKey::RETURN, AltoKey::SHIFT_LEFT, AltoKey::SHIFT_RIGHT }) {
    CHECK(widthOf(key) == 2);
  }
  CHECK(widthOf(AltoKey::SPACE) == 9);
}

TEST_CASE("AltoKeyboardLayout spreads the keys over the whole area, a row a fifth of its height, with a gap between keys") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.keyWidth() == doctest::Approx(39));
  CHECK(layout.frameOf(AltoKey::LOCK).minX() == doctest::Approx(4));
  CHECK(layout.frameOf(AltoKey::BLANK_TOP).maxX() == doctest::Approx(676));
  CHECK(layout.frameOf(AltoKey::ESC).width() == doctest::Approx(35));
  CHECK(layout.frameOf(AltoKey::RETURN).width() == doctest::Approx(74));
  CHECK(layout.frameOf(AltoKey::ESC).minY() == doctest::Approx(4));
  CHECK(layout.frameOf(AltoKey::SPACE).minY() == doctest::Approx(164));
  CHECK(layout.frameOf(AltoKey::SPACE).height() == doctest::Approx(36));
}

TEST_CASE("AltoKeyboardLayout puts Abort in the bottom row, right of the space bar and against the right edge") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.abortFrame().minX() > layout.frameOf(AltoKey::SPACE).maxX());
  CHECK(layout.abortFrame().maxX() == doctest::Approx(layout.frameOf(AltoKey::BLANK_TOP).maxX()));
  CHECK(layout.abortFrame().minY() == doctest::Approx(layout.frameOf(AltoKey::SPACE).minY()));
  CHECK(layout.abortFrame().width() == doctest::Approx(132.5));
}

TEST_CASE("AltoKeyboardLayout places the keys from the corner of its area") {
  const AltoKeyboardLayout layout(PageRect(100, 300, 680, 204));
  CHECK(layout.frameOf(AltoKey::ESC).minX() == doctest::Approx(143));
  CHECK(layout.frameOf(AltoKey::ESC).minY() == doctest::Approx(304));
}

TEST_CASE("AltoKeyboardLayout finds the key under a point") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.keyAt(PagePoint(60, 20)) == AltoKey::ESC);
  CHECK(layout.keyAt(PagePoint(610, 140)) == AltoKey::BLANK_BOTTOM);
  CHECK(layout.keyAt(PagePoint(340, 180)) == AltoKey::SPACE);
  CHECK(layout.keyAt(PagePoint(570, 100)) == AltoKey::RETURN);
}

TEST_CASE("AltoKeyboardLayout finds no key in the gaps between keys, beside a row or out of its area") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK_FALSE(layout.keyAt(PagePoint(80, 20)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(20, 20)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(60, 42)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(140, 180)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(600, 180)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(20, 300)).has_value());
}

TEST_CASE("AltoKeyboardLayout tells the keys a touch holds: the key under it, or left shift and SWAT together on Abort, as the Alto OS reads an abort") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.keysAt(PagePoint(60, 20)) == Keys{ AltoKey::ESC });
  CHECK(layout.keysAt(PagePoint(600, 180)) == Keys{ AltoKey::SHIFT_LEFT, AltoKey::BLANK_BOTTOM });
  CHECK(layout.keysAt(PagePoint(520, 180)).empty());
  CHECK(layout.keysAt(PagePoint(80, 20)).empty());
}

TEST_CASE("AltoKeyboardLayout labels the letter keys with their capital") {
  CHECK(labelOf(AltoKey::A) == "A");
  CHECK(labelOf(AltoKey::Q) == "Q");
  CHECK(labelOf(AltoKey::Z) == "Z");
}

TEST_CASE("AltoKeyboardLayout labels a key that types two characters with the shifted one above the other, as the Alto OS types them") {
  CHECK(labelOf(AltoKey::DIGIT_1) == "!\n1");
  CHECK(labelOf(AltoKey::DIGIT_6) == "~\n6");
  CHECK(labelOf(AltoKey::DIGIT_0) == ")\n0");
  CHECK(labelOf(AltoKey::PLUS) == "+\n=");
  CHECK(labelOf(AltoKey::BACKSLASH) == "|\n\\");
  CHECK(labelOf(AltoKey::LEFT_BRACKET) == "{\n[");
  CHECK(labelOf(AltoKey::RIGHT_BRACKET) == "}\n]");
  CHECK(labelOf(AltoKey::SEMICOLON) == ":\n;");
  CHECK(labelOf(AltoKey::QUOTE) == "\"\n'");
  CHECK(labelOf(AltoKey::COMMA) == "<\n,");
  CHECK(labelOf(AltoKey::PERIOD) == ">\n.");
  CHECK(labelOf(AltoKey::SLASH) == "?\n/");
  CHECK(labelOf(AltoKey::ARROW) == "\u2191\n\u2190");
  CHECK(labelOf(AltoKey::MINUS) == "-");
}

TEST_CASE("AltoKeyboardLayout labels the control keys with their names") {
  CHECK(labelOf(AltoKey::ESC) == "ESC");
  CHECK(labelOf(AltoKey::TAB) == "TAB");
  CHECK(labelOf(AltoKey::CTRL) == "CTRL");
  CHECK(labelOf(AltoKey::SHIFT_LEFT) == "SHIFT");
  CHECK(labelOf(AltoKey::SHIFT_RIGHT) == "SHIFT");
  CHECK(labelOf(AltoKey::LOCK) == "LOCK");
  CHECK(labelOf(AltoKey::RETURN) == "RETURN");
  CHECK(labelOf(AltoKey::LF) == "LF");
  CHECK(labelOf(AltoKey::BS) == "BS");
  CHECK(labelOf(AltoKey::DEL) == "DEL");
}

TEST_CASE("AltoKeyboardLayout leaves the top and middle blank keys and the space bar unlabelled") {
  CHECK(labelOf(AltoKey::BLANK_TOP).empty());
  CHECK(labelOf(AltoKey::BLANK_MIDDLE).empty());
  CHECK(labelOf(AltoKey::SPACE).empty());
}

TEST_CASE("AltoKeyboardLayout labels the bottom blank key SWAT, the key the Alto OS reads to abort a program or enter its debugger") {
  CHECK(labelOf(AltoKey::BLANK_BOTTOM) == "SWAT");
}
