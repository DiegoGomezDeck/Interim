#include "AltoKeyboardLayout.hpp"

#include <initializer_list>


namespace {

  struct LabelledKey {
    AltoKey     key;
    const char* label;
    double      width;
  };

  const double KEY           = 1;
  const double WIDE_KEY      = 2;
  const double DIGITS_COLUMN = 1;
  const double TAB_COLUMN    = 1.0 / 3;
  const double CTRL_COLUMN   = 2.0 / 3;
  const double LOCK_COLUMN   = 0;
  const double SPACE_COLUMN  = 11.0 / 3;
  const double SPACE_WIDTH   = 9;
  const int    ABORT_ROW     = 4;
  const double ABORT_WIDTH   = 3.5;
  const double ABORT_COLUMN  = AltoKeyboardLayout::COLUMNS - ABORT_WIDTH;

  void addKeys(std::vector<AltoKeyCap>* keyCaps, int row, double column, std::initializer_list<LabelledKey> keys) {
    for (const LabelledKey& key : keys) {
      keyCaps->push_back(AltoKeyCap{ key.key, key.label, row, column, key.width });
      column += key.width;
    }
  }

  std::vector<AltoKeyCap> microswitchKeyCaps() {
    std::vector<AltoKeyCap> keyCaps;
    addKeys(&keyCaps, 0, DIGITS_COLUMN, {
      { AltoKey::ESC, "ESC", KEY }, { AltoKey::DIGIT_1, "!\n1", KEY }, { AltoKey::DIGIT_2, "@\n2", KEY },
      { AltoKey::DIGIT_3, "#\n3", KEY }, { AltoKey::DIGIT_4, "$\n4", KEY }, { AltoKey::DIGIT_5, "%\n5", KEY },
      { AltoKey::DIGIT_6, "~\n6", KEY }, { AltoKey::DIGIT_7, "&\n7", KEY }, { AltoKey::DIGIT_8, "*\n8", KEY },
      { AltoKey::DIGIT_9, "(\n9", KEY }, { AltoKey::DIGIT_0, ")\n0", KEY }, { AltoKey::MINUS, "-", KEY },
      { AltoKey::PLUS, "+\n=", KEY }, { AltoKey::BACKSLASH, "|\n\\", KEY }, { AltoKey::LF, "LF", KEY },
      { AltoKey::DEL, "DEL", KEY }
    });
    addKeys(&keyCaps, 1, TAB_COLUMN, {
      { AltoKey::TAB, "TAB", WIDE_KEY }, { AltoKey::Q, "Q", KEY }, { AltoKey::W, "W", KEY }, { AltoKey::E, "E", KEY },
      { AltoKey::R, "R", KEY }, { AltoKey::T, "T", KEY }, { AltoKey::Y, "Y", KEY }, { AltoKey::U, "U", KEY },
      { AltoKey::I, "I", KEY }, { AltoKey::O, "O", KEY }, { AltoKey::P, "P", KEY },
      { AltoKey::LEFT_BRACKET, "{\n[", KEY }, { AltoKey::RIGHT_BRACKET, "}\n]", KEY },
      { AltoKey::ARROW, "\u2191\n\u2190", KEY }, { AltoKey::BS, "BS", KEY }, { AltoKey::BLANK_TOP, "", KEY }
    });
    addKeys(&keyCaps, 2, CTRL_COLUMN, {
      { AltoKey::CTRL, "CTRL", WIDE_KEY }, { AltoKey::A, "A", KEY }, { AltoKey::S, "S", KEY }, { AltoKey::D, "D", KEY },
      { AltoKey::F, "F", KEY }, { AltoKey::G, "G", KEY }, { AltoKey::H, "H", KEY }, { AltoKey::J, "J", KEY },
      { AltoKey::K, "K", KEY }, { AltoKey::L, "L", KEY }, { AltoKey::SEMICOLON, ":\n;", KEY },
      { AltoKey::QUOTE, "\"\n'", KEY }, { AltoKey::RETURN, "RETURN", WIDE_KEY }, { AltoKey::BLANK_MIDDLE, "", KEY }
    });
    addKeys(&keyCaps, 3, LOCK_COLUMN, {
      { AltoKey::LOCK, "LOCK", KEY }, { AltoKey::SHIFT_LEFT, "SHIFT", WIDE_KEY }, { AltoKey::Z, "Z", KEY }, { AltoKey::X, "X", KEY },
      { AltoKey::C, "C", KEY }, { AltoKey::V, "V", KEY }, { AltoKey::B, "B", KEY }, { AltoKey::N, "N", KEY },
      { AltoKey::M, "M", KEY }, { AltoKey::COMMA, "<\n,", KEY }, { AltoKey::PERIOD, ">\n.", KEY },
      { AltoKey::SLASH, "?\n/", KEY }, { AltoKey::SHIFT_RIGHT, "SHIFT", WIDE_KEY }, { AltoKey::BLANK_BOTTOM, "SWAT", KEY }
    });
    addKeys(&keyCaps, 4, SPACE_COLUMN, {
      { AltoKey::SPACE, "", SPACE_WIDTH }
    });
    return keyCaps;
  }

}

const std::vector<AltoKeyCap>& AltoKeyboardLayout::keyCaps() {
  static const std::vector<AltoKeyCap> KEY_CAPS = microswitchKeyCaps();
  return KEY_CAPS;
}

const std::vector<AltoKey>& AltoKeyboardLayout::abortChord() {
  static const std::vector<AltoKey> ABORT_CHORD = { AltoKey::SHIFT_LEFT, AltoKey::BLANK_BOTTOM };
  return ABORT_CHORD;
}

AltoKeyboardLayout::AltoKeyboardLayout(const PageRect& area) :
  _area(area)
{
}

const AltoKeyCap& AltoKeyboardLayout::keyCapOf(AltoKey key) {
  for (const AltoKeyCap& keyCap : keyCaps()) {
    if (keyCap.key == key) {
      return keyCap;
    }
  }
  return keyCaps().front();
}

double AltoKeyboardLayout::keyWidth() const {
  return (_area.width() - SPACING) / COLUMNS;
}

double AltoKeyboardLayout::rowHeight() const {
  return (_area.height() - SPACING) / ROWS;
}

PageRect AltoKeyboardLayout::frameOf(AltoKey key) const {
  return frameOf(keyCapOf(key));
}

PageRect AltoKeyboardLayout::abortFrame() const {
  return frameAt(ABORT_ROW, ABORT_COLUMN, ABORT_WIDTH);
}

PageRect AltoKeyboardLayout::frameOf(const AltoKeyCap& keyCap) const {
  return frameAt(keyCap.row, keyCap.column, keyCap.width);
}

PageRect AltoKeyboardLayout::frameAt(int row, double column, double width) const {
  return PageRect(
    _area.minX() + SPACING + column * keyWidth(),
    _area.minY() + SPACING + row * rowHeight(),
    width * keyWidth() - SPACING,
    rowHeight() - SPACING
  );
}

std::optional<AltoKey> AltoKeyboardLayout::keyAt(const PagePoint& point) const {
  for (const AltoKeyCap& keyCap : keyCaps()) {
    if (frameOf(keyCap).contains(point)) {
      return keyCap.key;
    }
  }
  return std::nullopt;
}

std::vector<AltoKey> AltoKeyboardLayout::keysAt(const PagePoint& point) const {
  if (abortFrame().contains(point)) {
    return abortChord();
  }
  const std::optional<AltoKey> key = keyAt(point);
  if (!key.has_value()) {
    return {};
  }
  return { *key };
}
