package com.consultar.interim.host.input;

import com.consultar.interim.input.AltoKey;
import com.consultar.interim.input.KeysetKey;
import java.util.TreeMap;

public class HIDKeyCodes {

   private TreeMap<Integer, AltoKey>   _altoKeys;
   private TreeMap<Integer, KeysetKey> _keysetKeys;

   private void addLetters() {
      AltoKey[] letters = { AltoKey.A, AltoKey.B, AltoKey.C, AltoKey.D, AltoKey.E, AltoKey.F, AltoKey.G, AltoKey.H, AltoKey.I, AltoKey.J, AltoKey.K,
            AltoKey.L, AltoKey.M, AltoKey.N, AltoKey.O, AltoKey.P, AltoKey.Q, AltoKey.R, AltoKey.S, AltoKey.T, AltoKey.U, AltoKey.V, AltoKey.W,
            AltoKey.X, AltoKey.Y, AltoKey.Z };
      int       usage   = HIDKeyCodes.KEYBOARD_A;
      for (final AltoKey letter : letters) {
         _altoKeys.put(usage++, letter);
      }
   }

   private void addDigits() {
      AltoKey[] digits = { AltoKey.DIGIT_1, AltoKey.DIGIT_2, AltoKey.DIGIT_3, AltoKey.DIGIT_4, AltoKey.DIGIT_5, AltoKey.DIGIT_6, AltoKey.DIGIT_7,
            AltoKey.DIGIT_8, AltoKey.DIGIT_9 };
      int       usage  = HIDKeyCodes.KEYBOARD_1;
      for (final AltoKey digit : digits) {
         _altoKeys.put(usage++, digit);
      }
      _altoKeys.put(HIDKeyCodes.KEYBOARD_0, AltoKey.DIGIT_0);
   }

   private void addOthers() {
      _altoKeys.put(HIDKeyCodes.KEYBOARD_SPACEBAR, AltoKey.SPACE);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_PERIOD, AltoKey.PERIOD);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_COMMA, AltoKey.COMMA);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_QUOTE, AltoKey.QUOTE);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_BACKSLASH, AltoKey.BACKSLASH);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_NON_US_BACKSLASH, AltoKey.BACKSLASH);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_SLASH, AltoKey.SLASH);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_EQUAL_SIGN, AltoKey.PLUS);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_HYPHEN, AltoKey.MINUS);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_ESCAPE, AltoKey.ESC);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_DELETE_FORWARD, AltoKey.DEL);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_LEFT_ARROW, AltoKey.ARROW);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_LEFT_SHIFT, AltoKey.SHIFT_LEFT);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_RIGHT_SHIFT, AltoKey.SHIFT_RIGHT);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_LEFT_CONTROL, AltoKey.CTRL);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_RIGHT_CONTROL, AltoKey.CTRL);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_RETURN_OR_ENTER, AltoKey.RETURN);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_F1, AltoKey.BLANK_TOP);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_F2, AltoKey.BLANK_MIDDLE);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_F3, AltoKey.BLANK_BOTTOM);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_F4, AltoKey.LOCK);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_DELETE_OR_BACKSPACE, AltoKey.BS);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_TAB, AltoKey.TAB);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_SEMICOLON, AltoKey.SEMICOLON);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_OPEN_BRACKET, AltoKey.LEFT_BRACKET);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_CLOSE_BRACKET, AltoKey.RIGHT_BRACKET);
      _altoKeys.put(HIDKeyCodes.KEYBOARD_DOWN_ARROW, AltoKey.LF);
   }

   private void addKeysetKeys() {
      _keysetKeys.put(HIDKeyCodes.KEYBOARD_F5, KeysetKey.KEY_0);
      _keysetKeys.put(HIDKeyCodes.KEYBOARD_F6, KeysetKey.KEY_1);
      _keysetKeys.put(HIDKeyCodes.KEYBOARD_F7, KeysetKey.KEY_2);
      _keysetKeys.put(HIDKeyCodes.KEYBOARD_F8, KeysetKey.KEY_3);
      _keysetKeys.put(HIDKeyCodes.KEYBOARD_F9, KeysetKey.KEY_4);
   }

   public static final int KEYBOARD_A                   = 0x04;
   public static final int KEYBOARD_1                   = 0x1E;
   public static final int KEYBOARD_0                   = 0x27;
   public static final int KEYBOARD_RETURN_OR_ENTER     = 0x28;
   public static final int KEYBOARD_ESCAPE              = 0x29;
   public static final int KEYBOARD_DELETE_OR_BACKSPACE = 0x2A;
   public static final int KEYBOARD_TAB                 = 0x2B;
   public static final int KEYBOARD_SPACEBAR            = 0x2C;
   public static final int KEYBOARD_HYPHEN              = 0x2D;
   public static final int KEYBOARD_EQUAL_SIGN          = 0x2E;
   public static final int KEYBOARD_OPEN_BRACKET        = 0x2F;
   public static final int KEYBOARD_CLOSE_BRACKET       = 0x30;
   public static final int KEYBOARD_BACKSLASH           = 0x31;
   public static final int KEYBOARD_SEMICOLON           = 0x33;
   public static final int KEYBOARD_QUOTE               = 0x34;
   public static final int KEYBOARD_COMMA               = 0x36;
   public static final int KEYBOARD_PERIOD              = 0x37;
   public static final int KEYBOARD_SLASH               = 0x38;
   public static final int KEYBOARD_F1                  = 0x3A;
   public static final int KEYBOARD_F2                  = 0x3B;
   public static final int KEYBOARD_F3                  = 0x3C;
   public static final int KEYBOARD_F4                  = 0x3D;
   public static final int KEYBOARD_F5                  = 0x3E;
   public static final int KEYBOARD_F6                  = 0x3F;
   public static final int KEYBOARD_F7                  = 0x40;
   public static final int KEYBOARD_F8                  = 0x41;
   public static final int KEYBOARD_F9                  = 0x42;
   public static final int KEYBOARD_DELETE_FORWARD      = 0x4C;
   public static final int KEYBOARD_LEFT_ARROW          = 0x50;
   public static final int KEYBOARD_DOWN_ARROW          = 0x51;
   public static final int KEYBOARD_NON_US_BACKSLASH    = 0x64;
   public static final int KEYBOARD_LEFT_CONTROL        = 0xE0;
   public static final int KEYBOARD_LEFT_SHIFT          = 0xE1;
   public static final int KEYBOARD_LEFT_GUI            = 0xE3;
   public static final int KEYBOARD_RIGHT_CONTROL       = 0xE4;
   public static final int KEYBOARD_RIGHT_SHIFT         = 0xE5;
   public static final int KEYBOARD_RIGHT_GUI           = 0xE7;

   public HIDKeyCodes() {
      _altoKeys   = new TreeMap<>();
      _keysetKeys = new TreeMap<>();
      addLetters();
      addDigits();
      addOthers();
      addKeysetKeys();
   }

   public final boolean isAltoKey(int usage) {
      return _altoKeys.containsKey(usage);
   }

   public final AltoKey altoKey(int usage) {
      return _altoKeys.get(usage);
   }

   public final boolean isKeysetKey(int usage) {
      return _keysetKeys.containsKey(usage);
   }

   public final KeysetKey keysetKey(int usage) {
      return _keysetKeys.get(usage);
   }

   public final boolean isCommand(int usage) {
      return usage == HIDKeyCodes.KEYBOARD_LEFT_GUI || usage == HIDKeyCodes.KEYBOARD_RIGHT_GUI;
   }

   public void dispose() {
   }

}
