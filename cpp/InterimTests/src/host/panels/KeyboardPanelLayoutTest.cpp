#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/AltoKeyboardLayout.hpp"
#include "panels/KeyboardPanelLayout.hpp"
#include "panels/MouseButtonsLayout.hpp"


static const PageRect PANEL(0, 0, 684, 256);
static const PageRect IPAD_11_PANEL(0, 0, 834, 256);
static const PageRect IPHONE_SE_PANEL(0, 0, 375, 201);

TEST_CASE("KeyboardPanelLayout gives the keys the panel under a row for Paste, Type and the mouse buttons") {
  CHECK(KeyboardPanelLayout(PANEL).keysArea() == PageRect(0, 52, 684, 204));
}

TEST_CASE("KeyboardPanelLayout puts Paste at the left of the row, as wide as the left shift under it") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.pasteFrame() == PageRect(4, 4, 96, 44));
  CHECK(layout.pasteFrame().width() == AltoKeyboardLayout(layout.keysArea()).frameOf(AltoKey::SHIFT_LEFT).width());
}

TEST_CASE("KeyboardPanelLayout puts Type half a key right of Paste, as wide as Paste") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.commandFrame() == PageRect(124, 4, 96, 44));
}

TEST_CASE("KeyboardPanelLayout gives RED, YELLOW and BLUE the rest of the row, half a key away from Type, up to the right edge of the keys") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.mouseButtonsArea() == PageRect(240, 0, 444, 52));
  CHECK(MouseButtonsLayout(layout.mouseButtonsArea()).frameOf(MouseButton::BLUE).maxX() == doctest::Approx(AltoKeyboardLayout(layout.keysArea()).frameOf(AltoKey::BLANK_TOP).maxX()));
}

TEST_CASE("KeyboardPanelLayout places the row and the keys from the corner of the panel") {
  const KeyboardPanelLayout layout(PageRect(100, 300, 684, 256));
  CHECK(layout.pasteFrame() == PageRect(104, 304, 96, 44));
  CHECK(layout.commandFrame() == PageRect(224, 304, 96, 44));
  CHECK(layout.mouseButtonsArea() == PageRect(340, 300, 444, 52));
  CHECK(layout.keysArea() == PageRect(100, 352, 684, 204));
}

TEST_CASE("KeyboardPanelLayout keeps the keys of the 11-inch iPad's panel as wide as they were, and 36 points tall, about 10 less than without the row") {
  const PageRect key = AltoKeyboardLayout(KeyboardPanelLayout(IPAD_11_PANEL).keysArea()).frameOf(AltoKey::A);
  CHECK(key.width() == doctest::Approx(AltoKeyboardLayout(IPAD_11_PANEL).frameOf(AltoKey::A).width()));
  CHECK(key.height() == doctest::Approx(36));
}

TEST_CASE("KeyboardPanelLayout gives the row the same share of a shorter panel as of the iPad's, so Paste, Type, the mouse buttons and the keys shrink together") {
  const KeyboardPanelLayout layout(PageRect(0, 0, 341, 128));
  CHECK(layout.mouseButtonsArea().height() == doctest::Approx(26));
  CHECK(layout.pasteFrame().height() == doctest::Approx(18));
  CHECK(layout.commandFrame().height() == doctest::Approx(18));
  CHECK(layout.keysArea() == PageRect(0, 26, 341, 102));
}

TEST_CASE("KeyboardPanelLayout keeps the keys of an iPhone SE's panel 27 points tall, under a row of 41") {
  const KeyboardPanelLayout layout(IPHONE_SE_PANEL);
  CHECK(layout.mouseButtonsArea().height() == doctest::Approx(41).epsilon(0.01));
  CHECK(AltoKeyboardLayout(layout.keysArea()).frameOf(AltoKey::A).height() == doctest::Approx(27).epsilon(0.01));
}
