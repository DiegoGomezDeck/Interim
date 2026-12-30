package com.consultar.interim.javadesktop;

import static java.awt.event.KeyEvent.*;
import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.input.*;
import com.consultar.interim.input.*;

class HIDUsages_JavaDesktopTest {

   private final HIDKeyCodes codes = new HIDKeyCodes();

   private AltoKey altoKeyOf(final int keyCode, final int location) {
      final int usage = HIDUsages_JavaDesktop.usageOf(keyCode, location);
      assertTrue(codes.isAltoKey(usage), getKeyText(keyCode) + " gives usage " + usage + ", which is no Alto key");
      return codes.altoKey(usage);
   }

   private AltoKey altoKeyOf(final int keyCode) {
      return altoKeyOf(keyCode, KEY_LOCATION_STANDARD);
   }

   @Test
   void eachLetterIsTheAltoKeyOfThatLetter() {
      for (int letter = 0; letter < 26; letter++) {
         assertEquals(AltoKey.valueOf(String.valueOf((char) ('A' + letter))), altoKeyOf(VK_A + letter));
      }
   }

   @Test
   void eachDigitIsTheAltoKeyOfThatDigit() {
      for (int digit = 0; digit <= 9; digit++) {
         assertEquals(AltoKey.valueOf("DIGIT_" + digit), altoKeyOf(VK_0 + digit));
      }
   }

   @Test
   void theOtherKeysAreTheAltoKeysInTheirPlacesOnAUSKeyboardAsOnTheWebAndIOS() {
      final Map<Integer, AltoKey> keys = new LinkedHashMap<>();
      keys.put(VK_SPACE, AltoKey.SPACE);
      keys.put(VK_PERIOD, AltoKey.PERIOD);
      keys.put(VK_COMMA, AltoKey.COMMA);
      keys.put(VK_QUOTE, AltoKey.QUOTE);
      keys.put(VK_BACK_SLASH, AltoKey.BACKSLASH);
      keys.put(VK_SLASH, AltoKey.SLASH);
      keys.put(VK_EQUALS, AltoKey.PLUS);
      keys.put(VK_MINUS, AltoKey.MINUS);
      keys.put(VK_ESCAPE, AltoKey.ESC);
      keys.put(VK_DELETE, AltoKey.DEL);
      keys.put(VK_LEFT, AltoKey.ARROW);
      keys.put(VK_DOWN, AltoKey.LF);
      keys.put(VK_ENTER, AltoKey.RETURN);
      keys.put(VK_F1, AltoKey.BLANK_TOP);
      keys.put(VK_F2, AltoKey.BLANK_MIDDLE);
      keys.put(VK_F3, AltoKey.BLANK_BOTTOM);
      keys.put(VK_F4, AltoKey.LOCK);
      keys.put(VK_BACK_SPACE, AltoKey.BS);
      keys.put(VK_TAB, AltoKey.TAB);
      keys.put(VK_SEMICOLON, AltoKey.SEMICOLON);
      keys.put(VK_OPEN_BRACKET, AltoKey.LEFT_BRACKET);
      keys.put(VK_CLOSE_BRACKET, AltoKey.RIGHT_BRACKET);
      keys.forEach((keyCode, altoKey) -> assertEquals(altoKey, altoKeyOf(keyCode), getKeyText(keyCode)));
   }

   @Test
   void eachShiftIsTheShiftOnItsSideAndEitherControlIsCTRL() {
      assertEquals(AltoKey.SHIFT_LEFT, altoKeyOf(VK_SHIFT, KEY_LOCATION_LEFT));
      assertEquals(AltoKey.SHIFT_RIGHT, altoKeyOf(VK_SHIFT, KEY_LOCATION_RIGHT));
      assertEquals(AltoKey.CTRL, altoKeyOf(VK_CONTROL, KEY_LOCATION_LEFT));
      assertEquals(AltoKey.CTRL, altoKeyOf(VK_CONTROL, KEY_LOCATION_RIGHT));
   }

   @Test
   void f5ToF9AreTheFiveKeysOfTheKeyset() {
      final int[] keyCodes = { VK_F5, VK_F6, VK_F7, VK_F8, VK_F9 };
      for (int key = 0; key < keyCodes.length; key++) {
         final int usage = HIDUsages_JavaDesktop.usageOf(keyCodes[key], KEY_LOCATION_STANDARD);
         assertTrue(codes.isKeysetKey(usage));
         assertEquals(KeysetKey.valueOf("KEY_" + key), codes.keysetKey(usage));
      }
   }

   @Test
   void eachAltIsTheOptionKeyOfItsSide() {
      assertEquals(0xE2, HIDUsages_JavaDesktop.usageOf(VK_ALT, KEY_LOCATION_LEFT));
      assertEquals(0xE6, HIDUsages_JavaDesktop.usageOf(VK_ALT, KEY_LOCATION_RIGHT));
      assertEquals(0xE6, HIDUsages_JavaDesktop.usageOf(VK_ALT_GRAPH, KEY_LOCATION_RIGHT));
   }

   @Test
   void theCommandKeysOfTheMacAndTheWindowsKeysAreCommands() {
      assertTrue(codes.isCommand(HIDUsages_JavaDesktop.usageOf(VK_META, KEY_LOCATION_LEFT)));
      assertTrue(codes.isCommand(HIDUsages_JavaDesktop.usageOf(VK_META, KEY_LOCATION_RIGHT)));
      assertTrue(codes.isCommand(HIDUsages_JavaDesktop.usageOf(VK_WINDOWS, KEY_LOCATION_LEFT)));
      assertTrue(codes.isCommand(HIDUsages_JavaDesktop.usageOf(VK_WINDOWS, KEY_LOCATION_RIGHT)));
   }

   @Test
   void aKeyOfTheNumericKeypadOrAKeyWithNoUsageIsNoUsage() {
      assertEquals(HIDUsages_JavaDesktop.NO_USAGE, HIDUsages_JavaDesktop.usageOf(VK_ENTER, KEY_LOCATION_NUMPAD));
      assertEquals(HIDUsages_JavaDesktop.NO_USAGE, HIDUsages_JavaDesktop.usageOf(VK_NUMPAD5, KEY_LOCATION_NUMPAD));
      assertEquals(HIDUsages_JavaDesktop.NO_USAGE, HIDUsages_JavaDesktop.usageOf(VK_HELP, KEY_LOCATION_STANDARD));
      assertFalse(codes.isAltoKey(HIDUsages_JavaDesktop.NO_USAGE));
      assertFalse(codes.isKeysetKey(HIDUsages_JavaDesktop.NO_USAGE));
   }

   @Test
   void capsLockIsItsUsageWhichNoAltoKeyHasAsOnTheWebAndIOS() {
      final int usage = HIDUsages_JavaDesktop.usageOf(VK_CAPS_LOCK, KEY_LOCATION_STANDARD);
      assertEquals(0x39, usage);
      assertFalse(codes.isAltoKey(usage));
   }

}
