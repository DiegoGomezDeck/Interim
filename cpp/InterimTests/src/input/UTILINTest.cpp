#include "doctest.h"

#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "input/UTILIN.hpp"


static const int            UTILIN_ADDRESS = 0177030;
static const unsigned short IDLE_WORD      = 0177777;

TEST_CASE("UTILIN reads all ones while no button nor keyset key is depressed and no printer is attached, as in ContrAlto 2, whose memory configuration switch, bit 6, reads 1 too") {
  const UTILIN utilin;
  CHECK(utilin.read() == IDLE_WORD);
}

TEST_CASE("UTILIN of an Alto I reads all ones while idle: bit 6 is SPARE1, pulled up by a 330 ohm resistor like the printer status bits (AltoI_Schematics MEM INT p.7), as in ContrAlto 2") {
  const UTILIN utilin(UTILIN::ALTO_I_IDLE);
  CHECK(utilin.read() == 0177777);
}

TEST_CASE("UTILIN of an Alto I reads a depressed button or keyset key as a 0 on its idle word, as ContrAlto 2 does for RED and keyset key 0") {
  UTILIN utilin(UTILIN::ALTO_I_IDLE);
  utilin.pressButton(MouseButton::RED);
  utilin.pressKeysetKey(KeysetKey::KEY_0);
  CHECK(utilin.read() == 0177573);
}

TEST_CASE("UTILIN reads a depressed mouse button as a 0: RED at bit 13, BLUE at bit 14, YELLOW at bit 15 (manual 5.2), as ContrAlto 2 does") {
  const MouseButton    buttons[] = { MouseButton::RED, MouseButton::BLUE, MouseButton::YELLOW };
  const unsigned short reads[]   = { 0177773, 0177775, 0177776 };
  for (int index = 0; index < 3; index++) {
    UTILIN utilin;
    utilin.pressButton(buttons[index]);
    CHECK(utilin.read() == reads[index]);
  }
}

TEST_CASE("UTILIN reads a depressed keyset key as a 0: key 0, the left-most, at bit 8 to key 4, the right-most, at bit 12 (manual 5.3), as ContrAlto 2 does") {
  const KeysetKey      keys[]  = { KeysetKey::KEY_0, KeysetKey::KEY_1, KeysetKey::KEY_2, KeysetKey::KEY_3, KeysetKey::KEY_4 };
  const unsigned short reads[] = { 0177577, 0177677, 0177737, 0177757, 0177767 };
  for (int index = 0; index < 5; index++) {
    UTILIN utilin;
    utilin.pressKeysetKey(keys[index]);
    CHECK(utilin.read() == reads[index]);
  }
}

TEST_CASE("UTILIN reads buttons and keyset keys depressed together, as ContrAlto 2 does for the 3 buttons, the 5 keyset keys and RED with keyset key 0") {
  UTILIN buttons;
  buttons.pressButton(MouseButton::RED);
  buttons.pressButton(MouseButton::BLUE);
  buttons.pressButton(MouseButton::YELLOW);
  CHECK(buttons.read() == 0177770);
  UTILIN keyset;
  keyset.pressKeysetKey(KeysetKey::KEY_0);
  keyset.pressKeysetKey(KeysetKey::KEY_1);
  keyset.pressKeysetKey(KeysetKey::KEY_2);
  keyset.pressKeysetKey(KeysetKey::KEY_3);
  keyset.pressKeysetKey(KeysetKey::KEY_4);
  CHECK(keyset.read() == 0177407);
  UTILIN chord;
  chord.pressButton(MouseButton::RED);
  chord.pressKeysetKey(KeysetKey::KEY_0);
  CHECK(chord.read() == 0177573);
}

TEST_CASE("UTILIN releases a button or keyset key, as ContrAlto 2 does for RED down then up") {
  UTILIN utilin;
  utilin.pressButton(MouseButton::RED);
  utilin.pressKeysetKey(KeysetKey::KEY_2);
  utilin.releaseButton(MouseButton::RED);
  utilin.releaseKeysetKey(KeysetKey::KEY_2);
  CHECK(utilin.read() == IDLE_WORD);
}

TEST_CASE("UTILIN ignores the release of a button or keyset key that is not depressed, unlike ContrAlto 2, whose XOR depresses it (177773 for RED, 177737 for keyset key 2)") {
  UTILIN utilin;
  utilin.releaseButton(MouseButton::RED);
  utilin.releaseKeysetKey(KeysetKey::KEY_2);
  CHECK(utilin.read() == IDLE_WORD);
}

TEST_CASE("UTILIN answers to its four addresses, 177030B to 177033B, which all read the same word (manual appendix B)") {
  CHECK_FALSE(UTILIN::isUTILIN(UTILIN_ADDRESS - 1));
  CHECK(UTILIN::isUTILIN(UTILIN_ADDRESS));
  CHECK(UTILIN::isUTILIN(UTILIN_ADDRESS + 3));
  CHECK_FALSE(UTILIN::isUTILIN(UTILIN_ADDRESS + 4));
}
