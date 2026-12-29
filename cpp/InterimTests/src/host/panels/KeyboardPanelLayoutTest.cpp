#include "doctest.h"

#include "GeometryPrinting.hpp"
#include "panels/AltoKeyboardLayout.hpp"
#include "panels/KeyboardPanelLayout.hpp"
#include "panels/MouseButtonsLayout.hpp"


static const PageRect PANEL(0, 0, 680, 256);
static const PageRect IPAD_11_PANEL(0, 0, 834, 256);
static const PageRect IPHONE_SE_PANEL(0, 0, 375, 201);

TEST_CASE("KeyboardPanelLayout gives the keys the panel under a row for the button that closes it, Paste, Type and the mouse buttons") {
  CHECK(KeyboardPanelLayout(PANEL).keysArea() == PageRect(0, 52, 680, 204));
}

TEST_CASE("KeyboardPanelLayout puts the button that closes the panel at the left of the row, two keys wide") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.closeFrame().minX() == 4);
  CHECK(layout.closeFrame().minY() == 4);
  CHECK(layout.closeFrame().width() == doctest::Approx(74));
  CHECK(layout.closeFrame().height() == 44);
}

TEST_CASE("KeyboardPanelLayout puts Paste right of the button that closes the panel, two keys and a half wide") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.pasteFrame().minX() == doctest::Approx(82));
  CHECK(layout.pasteFrame().minY() == 4);
  CHECK(layout.pasteFrame().width() == doctest::Approx(93.5));
  CHECK(layout.pasteFrame().height() == 44);
}

TEST_CASE("KeyboardPanelLayout puts Type half a key right of Paste, as wide as Paste") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.commandFrame().minX() == doctest::Approx(199));
  CHECK(layout.commandFrame().width() == doctest::Approx(layout.pasteFrame().width()));
}

TEST_CASE("KeyboardPanelLayout gives RED, YELLOW and BLUE the rest of the row, half a key away from Type, up to the right edge of the keys") {
  const KeyboardPanelLayout layout(PANEL);
  CHECK(layout.mouseButtonsArea().minX() == doctest::Approx(312));
  CHECK(layout.mouseButtonsArea().height() == 52);
  CHECK(MouseButtonsLayout(layout.mouseButtonsArea()).frameOf(MouseButton::BLUE).maxX() == doctest::Approx(AltoKeyboardLayout(layout.keysArea()).frameOf(AltoKey::BLANK_TOP).maxX()));
}

TEST_CASE("KeyboardPanelLayout places the row and the keys from the corner of the panel") {
  const KeyboardPanelLayout layout(PageRect(100, 300, 680, 256));
  CHECK(layout.pasteFrame().minX() == doctest::Approx(182));
  CHECK(layout.pasteFrame().minY() == 304);
  CHECK(layout.commandFrame().minX() == doctest::Approx(299));
  CHECK(layout.mouseButtonsArea().minX() == doctest::Approx(412));
  CHECK(layout.mouseButtonsArea().minY() == 300);
  CHECK(layout.keysArea() == PageRect(100, 352, 680, 204));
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

TEST_CASE("KeyboardPanelLayout has room for what Paste and Type do only on a page that is not narrow") {
  CHECK(KeyboardPanelLayout(PageRect(0, 0, 744, 270)).hasRoomForDetails());
  CHECK(KeyboardPanelLayout(PageRect(0, 0, 956, 200)).hasRoomForDetails());
  CHECK_FALSE(KeyboardPanelLayout(PageRect(0, 0, 440, 264)).hasRoomForDetails());
}

TEST_CASE("KeyboardPanelLayout keeps the keys of an iPhone SE's panel 27 points tall, under a row of 41") {
  const KeyboardPanelLayout layout(IPHONE_SE_PANEL);
  CHECK(layout.mouseButtonsArea().height() == doctest::Approx(41).epsilon(0.01));
  CHECK(AltoKeyboardLayout(layout.keysArea()).frameOf(AltoKey::A).height() == doctest::Approx(27).epsilon(0.01));
}
