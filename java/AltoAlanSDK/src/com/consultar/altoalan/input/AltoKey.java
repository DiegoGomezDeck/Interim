package com.consultar.altoalan.input;

public enum AltoKey {

   DIGIT_5,
   DIGIT_4,
   DIGIT_6,
   E,
   DIGIT_7,
   D,
   U,
   V,
   DIGIT_0,
   K,
   MINUS,
   P,
   SLASH,
   BACKSLASH,
   LF,
   BS,
   DIGIT_3,
   DIGIT_2,
   W,
   Q,
   S,
   A,
   DIGIT_9,
   I,
   X,
   O,
   L,
   COMMA,
   QUOTE,
   RIGHT_BRACKET,
   BLANK_MIDDLE,
   BLANK_TOP,
   DIGIT_1,
   ESC,
   TAB,
   F,
   CTRL,
   C,
   J,
   B,
   Z,
   SHIFT_LEFT,
   PERIOD,
   SEMICOLON,
   RETURN,
   ARROW,
   DEL,
   R,
   T,
   G,
   Y,
   H,
   DIGIT_8,
   N,
   M,
   LOCK,
   SPACE,
   LEFT_BRACKET,
   PLUS,
   SHIFT_RIGHT,
   BLANK_BOTTOM;

   public int getValue() {
      return ordinal();
   }

   public static AltoKey forValue(final int value) {
      return VALUES[value];
   }

   private static final AltoKey[] VALUES = values();

}
