package com.consultar.altoalan.input;

public class KeyboardCharacters {

   public static final int CHARACTERS = 0200;

   private AltoKey[] _keys    = new AltoKey[128];
   private boolean[] _shifted = new boolean[128];
   private boolean[] _typable = new boolean[128];

   private void add(int character, AltoKey key, boolean shifted) {
      _keys[character]    = key;
      _shifted[character] = shifted;
      _typable[character] = true;
   }

   private void addKey(int normal, int shifted, AltoKey key) {
      add(shifted, key, true);
      add(normal, key, false);
   }

   private void addLetters() {
      addKey('a', 'A', AltoKey.A);
      addKey('b', 'B', AltoKey.B);
      addKey('c', 'C', AltoKey.C);
      addKey('d', 'D', AltoKey.D);
      addKey('e', 'E', AltoKey.E);
      addKey('f', 'F', AltoKey.F);
      addKey('g', 'G', AltoKey.G);
      addKey('h', 'H', AltoKey.H);
      addKey('i', 'I', AltoKey.I);
      addKey('j', 'J', AltoKey.J);
      addKey('k', 'K', AltoKey.K);
      addKey('l', 'L', AltoKey.L);
      addKey('m', 'M', AltoKey.M);
      addKey('n', 'N', AltoKey.N);
      addKey('o', 'O', AltoKey.O);
      addKey('p', 'P', AltoKey.P);
      addKey('q', 'Q', AltoKey.Q);
      addKey('r', 'R', AltoKey.R);
      addKey('s', 'S', AltoKey.S);
      addKey('t', 'T', AltoKey.T);
      addKey('u', 'U', AltoKey.U);
      addKey('v', 'V', AltoKey.V);
      addKey('w', 'W', AltoKey.W);
      addKey('x', 'X', AltoKey.X);
      addKey('y', 'Y', AltoKey.Y);
      addKey('z', 'Z', AltoKey.Z);
   }

   private void addDigits() {
      addKey('1', '!', AltoKey.DIGIT_1);
      addKey('2', '@', AltoKey.DIGIT_2);
      addKey('3', '#', AltoKey.DIGIT_3);
      addKey('4', '$', AltoKey.DIGIT_4);
      addKey('5', '%', AltoKey.DIGIT_5);
      addKey('6', '~', AltoKey.DIGIT_6);
      addKey('7', '&', AltoKey.DIGIT_7);
      addKey('8', '*', AltoKey.DIGIT_8);
      addKey('9', '(', AltoKey.DIGIT_9);
      addKey('0', ')', AltoKey.DIGIT_0);
   }

   private void addPunctuation() {
      addKey('/', '?', AltoKey.SLASH);
      addKey('\\', '|', AltoKey.BACKSLASH);
      addKey('\'', '"', AltoKey.QUOTE);
      addKey(',', '<', AltoKey.COMMA);
      addKey('.', '>', AltoKey.PERIOD);
      addKey(';', ':', AltoKey.SEMICOLON);
      addKey('[', '{', AltoKey.LEFT_BRACKET);
      addKey(']', '}', AltoKey.RIGHT_BRACKET);
      addKey('=', '+', AltoKey.PLUS);
      addKey('_', '^', AltoKey.ARROW);
      addKey(' ', ' ', AltoKey.SPACE);
      add('-', AltoKey.MINUS, false);
      add('`', AltoKey.LF, true);
   }

   private void addLineEndsAndTab() {
      add('\r', AltoKey.RETURN, false);
      add('\n', AltoKey.RETURN, false);
      add('\t', AltoKey.TAB, false);
   }

   public KeyboardCharacters() {
      for (int character = 0; character < KeyboardCharacters.CHARACTERS; character++) {
         _shifted[character] = false;
         _typable[character] = false;
      }
      addLetters();
      addDigits();
      addPunctuation();
      addLineEndsAndTab();
   }

   public final boolean isTypable(int character) {
      return character >= 0 && character < KeyboardCharacters.CHARACTERS && _typable[character];
   }

   public final AltoKey keyOf(int character) {
      return _keys[character];
   }

   public final boolean isShifted(int character) {
      return _shifted[character];
   }

   public void dispose() {
   }

}
