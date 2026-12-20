#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/AltoKeyboardLayout.hpp"

#include <set>
#include <string>
#include <vector>


using Keys = std::vector<AltoKey>;

static const int      ALTO_KEYS = 61;
static const PageRect KEYBOARD(0, 0, 684, 204);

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

TEST_CASE("AltoKeyboardLayout puts ESC, the digits, -, =, \\, LF, BS and the top blank key in the top row, from left to right") {
  CHECK(rowOf(0) == Keys{
    AltoKey::ESC, AltoKey::DIGIT_1, AltoKey::DIGIT_2, AltoKey::DIGIT_3, AltoKey::DIGIT_4, AltoKey::DIGIT_5,
    AltoKey::DIGIT_6, AltoKey::DIGIT_7, AltoKey::DIGIT_8, AltoKey::DIGIT_9, AltoKey::DIGIT_0, AltoKey::MINUS,
    AltoKey::PLUS, AltoKey::BACKSLASH, AltoKey::LF, AltoKey::BS, AltoKey::BLANK_TOP
  });
}

TEST_CASE("AltoKeyboardLayout puts TAB, Q to P, [, ], the arrow and DEL in the second row") {
  CHECK(rowOf(1) == Keys{
    AltoKey::TAB, AltoKey::Q, AltoKey::W, AltoKey::E, AltoKey::R, AltoKey::T, AltoKey::Y, AltoKey::U, AltoKey::I,
    AltoKey::O, AltoKey::P, AltoKey::LEFT_BRACKET, AltoKey::RIGHT_BRACKET, AltoKey::ARROW, AltoKey::DEL
  });
}

TEST_CASE("AltoKeyboardLayout puts CTRL, A to L, ;, ', RETURN and the middle blank key in the third row") {
  CHECK(rowOf(2) == Keys{
    AltoKey::CTRL, AltoKey::A, AltoKey::S, AltoKey::D, AltoKey::F, AltoKey::G, AltoKey::H, AltoKey::J, AltoKey::K,
    AltoKey::L, AltoKey::SEMICOLON, AltoKey::QUOTE, AltoKey::RETURN, AltoKey::BLANK_MIDDLE
  });
}

TEST_CASE("AltoKeyboardLayout puts the shifts around Z to / and the bottom blank key right of the right shift in the fourth row") {
  CHECK(rowOf(3) == Keys{
    AltoKey::SHIFT_LEFT, AltoKey::Z, AltoKey::X, AltoKey::C, AltoKey::V, AltoKey::B, AltoKey::N, AltoKey::M,
    AltoKey::COMMA, AltoKey::PERIOD, AltoKey::SLASH, AltoKey::SHIFT_RIGHT, AltoKey::BLANK_BOTTOM
  });
}

TEST_CASE("AltoKeyboardLayout puts LOCK and the space bar in the bottom row") {
  CHECK(rowOf(4) == Keys{ AltoKey::LOCK, AltoKey::SPACE });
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
    CHECK(right <= AltoKeyboardLayout::COLUMNS);
  }
}

TEST_CASE("AltoKeyboardLayout fills the four upper rows to the right edge of the keyboard") {
  for (int row = 0; row < 4; row++) {
    const AltoKey rightmost = rowOf(row).back();
    for (const AltoKeyCap& keyCap : AltoKeyboardLayout::keyCaps()) {
      if (keyCap.key == rightmost) {
        CHECK(keyCap.column + keyCap.width == AltoKeyboardLayout::COLUMNS);
      }
    }
  }
}

TEST_CASE("AltoKeyboardLayout spreads the keys over the whole area, a key width the area's width over 17, a row a fifth of its height, with a gap between keys") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.frameOf(AltoKey::ESC) == PageRect(4, 4, 36, 36));
  CHECK(layout.frameOf(AltoKey::BLANK_TOP) == PageRect(644, 4, 36, 36));
  CHECK(layout.frameOf(AltoKey::Q) == PageRect(84, 44, 36, 36));
  CHECK(layout.frameOf(AltoKey::RETURN) == PageRect(524, 84, 116, 36));
  CHECK(layout.frameOf(AltoKey::SHIFT_LEFT) == PageRect(4, 124, 96, 36));
  CHECK(layout.frameOf(AltoKey::SPACE) == PageRect(164, 164, 356, 36));
}

TEST_CASE("AltoKeyboardLayout puts Abort in the bottom row, right of the space bar, as wide as the right shift and against the right edge under SWAT") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.abortFrame() == PageRect(544, 164, 136, 36));
  CHECK(layout.abortFrame().width() == layout.frameOf(AltoKey::SHIFT_RIGHT).width());
  CHECK(layout.abortFrame().maxX() == layout.frameOf(AltoKey::BLANK_BOTTOM).maxX());
}

TEST_CASE("AltoKeyboardLayout places the keys from the corner of its area") {
  const AltoKeyboardLayout layout(PageRect(100, 300, 684, 204));
  CHECK(layout.frameOf(AltoKey::ESC) == PageRect(104, 304, 36, 36));
}

TEST_CASE("AltoKeyboardLayout finds the key under a point") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.keyAt(PagePoint(20, 20)) == AltoKey::ESC);
  CHECK(layout.keyAt(PagePoint(679, 159)) == AltoKey::BLANK_BOTTOM);
  CHECK(layout.keyAt(PagePoint(340, 180)) == AltoKey::SPACE);
  CHECK(layout.keyAt(PagePoint(600, 100)) == AltoKey::RETURN);
}

TEST_CASE("AltoKeyboardLayout finds no key in the gaps between keys, beside the space bar or out of its area") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK_FALSE(layout.keyAt(PagePoint(42, 20)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(20, 42)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(140, 180)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(600, 180)).has_value());
  CHECK_FALSE(layout.keyAt(PagePoint(20, 300)).has_value());
}

TEST_CASE("AltoKeyboardLayout tells the keys a touch holds: the key under it, or left shift and SWAT together on Abort, as the Alto OS reads an abort") {
  const AltoKeyboardLayout layout(KEYBOARD);
  CHECK(layout.keysAt(PagePoint(20, 20)) == Keys{ AltoKey::ESC });
  CHECK(layout.keysAt(PagePoint(600, 180)) == Keys{ AltoKey::SHIFT_LEFT, AltoKey::BLANK_BOTTOM });
  CHECK(layout.keysAt(PagePoint(540, 180)).empty());
  CHECK(layout.keysAt(PagePoint(42, 20)).empty());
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
