package com.consultar.interim.javadesktop;

import static java.awt.event.KeyEvent.*;

import java.util.*;

public class HIDUsages_JavaDesktop {

   public static final int NO_USAGE = 0;

   private static final int   KEYBOARD_A    = 0x04;
   private static final int   KEYBOARD_1    = 0x1E;
   private static final int   KEYBOARD_0    = 0x27;
   private static final int   KEYBOARD_F1   = 0x3A;
   private static final int   LETTERS       = 26;
   private static final int   DIGITS_FROM_1 = 9;
   private static final int   FUNCTION_KEYS = 12;
   private static final int   LOCATION_BITS = 3;
   private static final int   LEFT_CONTROL  = 0xE0;
   private static final int   LEFT_SHIFT    = 0xE1;
   private static final int   LEFT_OPTION   = 0xE2;
   private static final int   LEFT_GUI      = 0xE3;
   private static final int   RIGHT_CONTROL = 0xE4;
   private static final int   RIGHT_SHIFT   = 0xE5;
   private static final int   RIGHT_OPTION  = 0xE6;
   private static final int   RIGHT_GUI     = 0xE7;
   private static final int[] KEYS;
   private static final int[] USAGES;

   static {
      final SortedMap<Integer, Integer> table = table();
      KEYS   = table.keySet().stream().mapToInt(Integer::intValue).toArray();
      USAGES = table.values().stream().mapToInt(Integer::intValue).toArray();
   }

   private static int keyOf(final int keyCode, final int location) {
      return (keyCode << LOCATION_BITS) | location;
   }

   private static void put(final SortedMap<Integer, Integer> table, final int keyCode, final int usage) {
      table.put(keyOf(keyCode, KEY_LOCATION_STANDARD), usage);
   }

   private static void putSides(final SortedMap<Integer, Integer> table, final int keyCode, final int left, final int right) {
      table.put(keyOf(keyCode, KEY_LOCATION_LEFT), left);
      table.put(keyOf(keyCode, KEY_LOCATION_RIGHT), right);
   }

   private static void putLettersAndDigits(final SortedMap<Integer, Integer> table) {
      for (int letter = 0; letter < LETTERS; letter++) {
         put(table, VK_A + letter, KEYBOARD_A + letter);
      }
      for (int digit = 0; digit < DIGITS_FROM_1; digit++) {
         put(table, VK_1 + digit, KEYBOARD_1 + digit);
      }
      put(table, VK_0, KEYBOARD_0);
   }

   private static void putFunctionKeys(final SortedMap<Integer, Integer> table) {
      for (int key = 0; key < FUNCTION_KEYS; key++) {
         put(table, VK_F1 + key, KEYBOARD_F1 + key);
      }
   }

   private static void putOthers(final SortedMap<Integer, Integer> table) {
      put(table, VK_ENTER, 0x28);
      put(table, VK_ESCAPE, 0x29);
      put(table, VK_BACK_SPACE, 0x2A);
      put(table, VK_TAB, 0x2B);
      put(table, VK_SPACE, 0x2C);
      put(table, VK_MINUS, 0x2D);
      put(table, VK_EQUALS, 0x2E);
      put(table, VK_OPEN_BRACKET, 0x2F);
      put(table, VK_CLOSE_BRACKET, 0x30);
      put(table, VK_BACK_SLASH, 0x31);
      put(table, VK_SEMICOLON, 0x33);
      put(table, VK_QUOTE, 0x34);
      put(table, VK_BACK_QUOTE, 0x35);
      put(table, VK_COMMA, 0x36);
      put(table, VK_PERIOD, 0x37);
      put(table, VK_SLASH, 0x38);
      put(table, VK_CAPS_LOCK, 0x39);
      put(table, VK_INSERT, 0x49);
      put(table, VK_HOME, 0x4A);
      put(table, VK_PAGE_UP, 0x4B);
      put(table, VK_DELETE, 0x4C);
      put(table, VK_END, 0x4D);
      put(table, VK_PAGE_DOWN, 0x4E);
      put(table, VK_RIGHT, 0x4F);
      put(table, VK_LEFT, 0x50);
      put(table, VK_DOWN, 0x51);
      put(table, VK_UP, 0x52);
   }

   private static void putModifiers(final SortedMap<Integer, Integer> table) {
      putSides(table, VK_CONTROL, LEFT_CONTROL, RIGHT_CONTROL);
      putSides(table, VK_SHIFT, LEFT_SHIFT, RIGHT_SHIFT);
      putSides(table, VK_ALT, LEFT_OPTION, RIGHT_OPTION);
      putSides(table, VK_ALT_GRAPH, LEFT_OPTION, RIGHT_OPTION);
      putSides(table, VK_META, LEFT_GUI, RIGHT_GUI);
      putSides(table, VK_WINDOWS, LEFT_GUI, RIGHT_GUI);
   }

   private static SortedMap<Integer, Integer> table() {
      final SortedMap<Integer, Integer> table = new TreeMap<>();
      putLettersAndDigits(table);
      putFunctionKeys(table);
      putOthers(table);
      putModifiers(table);
      return table;
   }

   public static int usageOf(final int keyCode, final int location) {
      final int found = Arrays.binarySearch(KEYS, keyOf(keyCode, location));
      return found < 0 ? NO_USAGE : USAGES[found];
   }

}
