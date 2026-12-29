#include "AltoKeyboardLayout.hpp"

#include "panels/LabelledKey.hpp"


static const double KEY           = 1;
static const double WIDE_KEY      = 2;
static const double DIGITS_COLUMN = 1;
static const double TAB_COLUMN    = 1.0 / 3;
static const double CTRL_COLUMN   = 2.0 / 3;
static const double LOCK_COLUMN   = 0;
static const double SPACE_COLUMN  = 11.0 / 3;
static const double SPACE_WIDTH   = 9;
static const int    ABORT_ROW     = 4;
static const double ABORT_WIDTH   = 3.5;
static const double ABORT_COLUMN  = AltoKeyboardLayout::COLUMNS - ABORT_WIDTH;

static void addKeys(std::vector<AltoKeyCap>* keyCaps, int row, double firstColumn, const std::vector<LabelledKey>& keys) {
  double column = firstColumn;
  for (const LabelledKey& key : keys) {
    keyCaps->push_back(AltoKeyCap(key.key(), key.label(), row, column, key.width()));
    column += key.width();
  }
}

static std::vector<AltoKeyCap> microswitchKeyCaps() {
  std::vector<AltoKeyCap> keyCaps;
  addKeys(&keyCaps, 0, DIGITS_COLUMN, {
    LabelledKey(AltoKey::ESC, "ESC", KEY), LabelledKey(AltoKey::DIGIT_1, "!\n1", KEY), LabelledKey(AltoKey::DIGIT_2, "@\n2", KEY),
    LabelledKey(AltoKey::DIGIT_3, "#\n3", KEY), LabelledKey(AltoKey::DIGIT_4, "$\n4", KEY), LabelledKey(AltoKey::DIGIT_5, "%\n5", KEY),
    LabelledKey(AltoKey::DIGIT_6, "~\n6", KEY), LabelledKey(AltoKey::DIGIT_7, "&\n7", KEY), LabelledKey(AltoKey::DIGIT_8, "*\n8", KEY),
    LabelledKey(AltoKey::DIGIT_9, "(\n9", KEY), LabelledKey(AltoKey::DIGIT_0, ")\n0", KEY), LabelledKey(AltoKey::MINUS, "-", KEY),
    LabelledKey(AltoKey::PLUS, "+\n=", KEY), LabelledKey(AltoKey::BACKSLASH, "|\n\\", KEY), LabelledKey(AltoKey::LF, "LF", KEY),
    LabelledKey(AltoKey::DEL, "DEL", KEY)
  });
  addKeys(&keyCaps, 1, TAB_COLUMN, {
    LabelledKey(AltoKey::TAB, "TAB", WIDE_KEY), LabelledKey(AltoKey::Q, "Q", KEY), LabelledKey(AltoKey::W, "W", KEY), LabelledKey(AltoKey::E, "E", KEY),
    LabelledKey(AltoKey::R, "R", KEY), LabelledKey(AltoKey::T, "T", KEY), LabelledKey(AltoKey::Y, "Y", KEY), LabelledKey(AltoKey::U, "U", KEY),
    LabelledKey(AltoKey::I, "I", KEY), LabelledKey(AltoKey::O, "O", KEY), LabelledKey(AltoKey::P, "P", KEY),
    LabelledKey(AltoKey::LEFT_BRACKET, "{\n[", KEY), LabelledKey(AltoKey::RIGHT_BRACKET, "}\n]", KEY),
    LabelledKey(AltoKey::ARROW, "\u2191\n\u2190", KEY), LabelledKey(AltoKey::BS, "BS", KEY), LabelledKey(AltoKey::BLANK_TOP, "", KEY)
  });
  addKeys(&keyCaps, 2, CTRL_COLUMN, {
    LabelledKey(AltoKey::CTRL, "CTRL", WIDE_KEY), LabelledKey(AltoKey::A, "A", KEY), LabelledKey(AltoKey::S, "S", KEY), LabelledKey(AltoKey::D, "D", KEY),
    LabelledKey(AltoKey::F, "F", KEY), LabelledKey(AltoKey::G, "G", KEY), LabelledKey(AltoKey::H, "H", KEY), LabelledKey(AltoKey::J, "J", KEY),
    LabelledKey(AltoKey::K, "K", KEY), LabelledKey(AltoKey::L, "L", KEY), LabelledKey(AltoKey::SEMICOLON, ":\n;", KEY),
    LabelledKey(AltoKey::QUOTE, "\"\n'", KEY), LabelledKey(AltoKey::RETURN, "RETURN", WIDE_KEY), LabelledKey(AltoKey::BLANK_MIDDLE, "", KEY)
  });
  addKeys(&keyCaps, 3, LOCK_COLUMN, {
    LabelledKey(AltoKey::LOCK, "LOCK", KEY), LabelledKey(AltoKey::SHIFT_LEFT, "SHIFT", WIDE_KEY), LabelledKey(AltoKey::Z, "Z", KEY), LabelledKey(AltoKey::X, "X", KEY),
    LabelledKey(AltoKey::C, "C", KEY), LabelledKey(AltoKey::V, "V", KEY), LabelledKey(AltoKey::B, "B", KEY), LabelledKey(AltoKey::N, "N", KEY),
    LabelledKey(AltoKey::M, "M", KEY), LabelledKey(AltoKey::COMMA, "<\n,", KEY), LabelledKey(AltoKey::PERIOD, ">\n.", KEY),
    LabelledKey(AltoKey::SLASH, "?\n/", KEY), LabelledKey(AltoKey::SHIFT_RIGHT, "SHIFT", WIDE_KEY), LabelledKey(AltoKey::BLANK_BOTTOM, "SWAT", KEY)
  });
  addKeys(&keyCaps, 4, SPACE_COLUMN, {
    LabelledKey(AltoKey::SPACE, "", SPACE_WIDTH)
  });
  return keyCaps;
}

static const std::vector<AltoKeyCap> KEY_CAPS    = microswitchKeyCaps();
static const std::vector<AltoKey>    ABORT_CHORD = { AltoKey::SHIFT_LEFT, AltoKey::BLANK_BOTTOM };

const std::vector<AltoKeyCap>& AltoKeyboardLayout::keyCaps() {
  return KEY_CAPS;
}

const std::vector<AltoKey>& AltoKeyboardLayout::abortChord() {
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
    return std::vector<AltoKey>();
  }
  return std::vector<AltoKey>{ *key };
}
