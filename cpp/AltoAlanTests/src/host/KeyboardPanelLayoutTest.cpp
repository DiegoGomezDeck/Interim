#include "doctest.h"

#include "AltoKeyboardLayout.hpp"
#include "GeometryPrinting.hpp"
#include "KeyboardPanelLayout.hpp"
#include "MouseButtonsLayout.hpp"


static const PageRect PANEL(0, 0, 684, 256);
static const PageRect IPAD_11_PANEL(0, 0, 834, 256);

TEST_CASE("KeyboardPanelLayout gives the keys the panel under a row for Paste and the mouse buttons") {
  CHECK(KeyboardPanelLayout(PANEL).keysArea() == PageRect(0, 52, 684, 204));
}

TEST_CASE("KeyboardPanelLayout puts Paste at the left of the row, as wide as the left shift under it") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.pasteFrame() == PageRect(4, 4, 96, 44));
  CHECK(layout.pasteFrame().width() == AltoKeyboardLayout(layout.keysArea()).frameOf(AltoKey::SHIFT_LEFT).width());
}

TEST_CASE("KeyboardPanelLayout gives RED, YELLOW and BLUE the rest of the row, half a key away from Paste, up to the right edge of the keys") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.mouseButtonsArea() == PageRect(120, 0, 564, 52));
  CHECK(MouseButtonsLayout(layout.mouseButtonsArea()).frameOf(MouseButton::BLUE).maxX() == doctest::Approx(AltoKeyboardLayout(layout.keysArea()).frameOf(AltoKey::BLANK_TOP).maxX()));
}

TEST_CASE("KeyboardPanelLayout places the row and the keys from the corner of the panel") {
  const KeyboardPanelLayout layout(PageRect(100, 300, 684, 256));
  CHECK(layout.pasteFrame() == PageRect(104, 304, 96, 44));
  CHECK(layout.mouseButtonsArea() == PageRect(220, 300, 564, 52));
  CHECK(layout.keysArea() == PageRect(100, 352, 684, 204));
}

TEST_CASE("KeyboardPanelLayout keeps the keys of the 11-inch iPad's panel as wide as they were, and 36 points tall, about 10 less than without the row") {
  const PageRect key = AltoKeyboardLayout(KeyboardPanelLayout(IPAD_11_PANEL).keysArea()).frameOf(AltoKey::A);
  CHECK(key.width() == doctest::Approx(AltoKeyboardLayout(IPAD_11_PANEL).frameOf(AltoKey::A).width()));
  CHECK(key.height() == doctest::Approx(36));
}
