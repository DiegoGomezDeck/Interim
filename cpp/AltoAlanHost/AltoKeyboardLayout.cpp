#include "AltoKeyboardLayout.hpp"

#include <initializer_list>


namespace {

  struct KeyWidth {
    AltoKey key;
    double  width;
  };

  const double KEY = 1;

  void addKeys(std::vector<AltoKeyCap>* keyCaps, int row, double column, std::initializer_list<KeyWidth> keys) {
    for (const KeyWidth& key : keys) {
      keyCaps->push_back(AltoKeyCap{ key.key, row, column, key.width });
      column += key.width;
    }
  }

  std::vector<AltoKeyCap> microswitchKeyCaps() {
    std::vector<AltoKeyCap> keyCaps;
    addKeys(&keyCaps, 0, 0, {
      { AltoKey::ESC, KEY }, { AltoKey::DIGIT_1, KEY }, { AltoKey::DIGIT_2, KEY }, { AltoKey::DIGIT_3, KEY },
      { AltoKey::DIGIT_4, KEY }, { AltoKey::DIGIT_5, KEY }, { AltoKey::DIGIT_6, KEY }, { AltoKey::DIGIT_7, KEY },
      { AltoKey::DIGIT_8, KEY }, { AltoKey::DIGIT_9, KEY }, { AltoKey::DIGIT_0, KEY }, { AltoKey::MINUS, KEY },
      { AltoKey::PLUS, KEY }, { AltoKey::BACKSLASH, KEY }, { AltoKey::LF, KEY }, { AltoKey::BS, KEY },
      { AltoKey::BLANK_TOP, KEY }
    });
    addKeys(&keyCaps, 1, 0, {
      { AltoKey::TAB, 2 }, { AltoKey::Q, KEY }, { AltoKey::W, KEY }, { AltoKey::E, KEY }, { AltoKey::R, KEY },
      { AltoKey::T, KEY }, { AltoKey::Y, KEY }, { AltoKey::U, KEY }, { AltoKey::I, KEY }, { AltoKey::O, KEY },
      { AltoKey::P, KEY }, { AltoKey::LEFT_BRACKET, KEY }, { AltoKey::RIGHT_BRACKET, KEY }, { AltoKey::ARROW, KEY },
      { AltoKey::DEL, 2 }
    });
    addKeys(&keyCaps, 2, 0, {
      { AltoKey::CTRL, 2 }, { AltoKey::A, KEY }, { AltoKey::S, KEY }, { AltoKey::D, KEY }, { AltoKey::F, KEY },
      { AltoKey::G, KEY }, { AltoKey::H, KEY }, { AltoKey::J, KEY }, { AltoKey::K, KEY }, { AltoKey::L, KEY },
      { AltoKey::SEMICOLON, KEY }, { AltoKey::QUOTE, KEY }, { AltoKey::RETURN, 3 }, { AltoKey::BLANK_MIDDLE, KEY }
    });
    addKeys(&keyCaps, 3, 0, {
      { AltoKey::SHIFT_LEFT, 2.5 }, { AltoKey::Z, KEY }, { AltoKey::X, KEY }, { AltoKey::C, KEY },
      { AltoKey::V, KEY }, { AltoKey::B, KEY }, { AltoKey::N, KEY }, { AltoKey::M, KEY }, { AltoKey::COMMA, KEY },
      { AltoKey::PERIOD, KEY }, { AltoKey::SLASH, KEY }, { AltoKey::SHIFT_RIGHT, 3.5 }, { AltoKey::BLANK_BOTTOM, KEY }
    });
    addKeys(&keyCaps, 4, 0, { { AltoKey::LOCK, 2.5 } });
    addKeys(&keyCaps, 4, 4, { { AltoKey::SPACE, 9 } });
    return keyCaps;
  }

}

const std::vector<AltoKeyCap>& AltoKeyboardLayout::keyCaps() {
  static const std::vector<AltoKeyCap> KEY_CAPS = microswitchKeyCaps();
  return KEY_CAPS;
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

PageRect AltoKeyboardLayout::frameOf(const AltoKeyCap& keyCap) const {
  return PageRect(
    _area.minX() + SPACING + keyCap.column * keyWidth(),
    _area.minY() + SPACING + keyCap.row * rowHeight(),
    keyCap.width * keyWidth() - SPACING,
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
