#include "doctest.h"

#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "input/UTILIN.hpp"
#include "snapshot/SnapshotCopy.hpp"


static const int            UTILIN_ADDRESS = 0177030;
static const unsigned short IDLE_WORD      = 0176777;

TEST_CASE("UTILIN reads 176777 while no button nor keyset key is depressed and no printer is attached: bit 6 is THE SWITCH, pulled up and XORed with MAR(00) into the bank select, 0 in its normal position (217173G sh.7, sh.15; manual May79 5.5; AltoDefs.d UtilIn.memConfig \"0 = normal\"), where ContrAlto 2 reads 177777") {
  const UTILIN utilin;
  CHECK(utilin.read() == IDLE_WORD);
}

TEST_CASE("UTILIN reads THE SWITCH at bit 6 counted from the most significant bit, 001000B, and the printer status bit 5, 002000B, as 1: the manual numbers UTILIN[0] the most significant bit (May79 5.2, 5.4.1 UTILIN[6] memory configuration switch, 5.5 switch_UTILIN[6]), AltoDefs.d UtilIn is blank bit 6 then memConfig, and 216645B sh.14 8121 A85 puts THE SWITCH on BUS(06)") {
  const unsigned short theSwitch     = 0001000;
  const unsigned short printerBit5   = 0002000;
  const UTILIN         utilin;
  CHECK((utilin.read() & theSwitch) == 0);
  CHECK((utilin.read() & printerBit5) == printerBit5);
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

TEST_CASE("UTILIN reads a depressed mouse button as a 0: RED at bit 13, BLUE at bit 14, YELLOW at bit 15 (manual 5.2), as ContrAlto 2 does, whose bit 6 reads 1 (177773, 177775, 177776)") {
  const MouseButton    buttons[] = { MouseButton::RED, MouseButton::BLUE, MouseButton::YELLOW };
  const unsigned short reads[]   = { 0176773, 0176775, 0176776 };
  for (int index = 0; index < 3; index++) {
    UTILIN utilin;
    utilin.pressButton(buttons[index]);
    CHECK(utilin.read() == reads[index]);
  }
}

TEST_CASE("UTILIN reads a depressed keyset key as a 0: key 0, the left-most, at bit 8 to key 4, the right-most, at bit 12 (manual 5.3), as ContrAlto 2 does, whose bit 6 reads 1 (177577 to 177767)") {
  const KeysetKey      keys[]  = { KeysetKey::KEY_0, KeysetKey::KEY_1, KeysetKey::KEY_2, KeysetKey::KEY_3, KeysetKey::KEY_4 };
  const unsigned short reads[] = { 0176577, 0176677, 0176737, 0176757, 0176767 };
  for (int index = 0; index < 5; index++) {
    UTILIN utilin;
    utilin.pressKeysetKey(keys[index]);
    CHECK(utilin.read() == reads[index]);
  }
}

TEST_CASE("UTILIN reads buttons and keyset keys depressed together, as ContrAlto 2 does for the 3 buttons, the 5 keyset keys and RED with keyset key 0, but for bit 6 (177770, 177407, 177573)") {
  UTILIN buttons;
  buttons.pressButton(MouseButton::RED);
  buttons.pressButton(MouseButton::BLUE);
  buttons.pressButton(MouseButton::YELLOW);
  CHECK(buttons.read() == 0176770);
  UTILIN keyset;
  keyset.pressKeysetKey(KeysetKey::KEY_0);
  keyset.pressKeysetKey(KeysetKey::KEY_1);
  keyset.pressKeysetKey(KeysetKey::KEY_2);
  keyset.pressKeysetKey(KeysetKey::KEY_3);
  keyset.pressKeysetKey(KeysetKey::KEY_4);
  CHECK(keyset.read() == 0176407);
  UTILIN chord;
  chord.pressButton(MouseButton::RED);
  chord.pressKeysetKey(KeysetKey::KEY_0);
  CHECK(chord.read() == 0176573);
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

TEST_CASE("UTILIN restored from a snapshot has the mouse buttons and keyset keys depressed that it was saved with") {
  UTILIN saved;
  UTILIN restored;
  saved.pressButton(MouseButton::RED);
  saved.pressKeysetKey(KeysetKey::KEY_3);
  restored.pressButton(MouseButton::BLUE);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.read() == saved.read());
  CHECK(restored.read() != IDLE_WORD);
}
