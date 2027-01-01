package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class Keyboard {

   public static final int  WORDS     = 4;
   public static final int  KEY_COUNT = 61;
   private static final int KBDAD     = 0177034;

   private int[]                  _wordOf    = new int[61];
   private int[]                  _bitOf     = new int[61];
   private short[]                _depressed = new short[4];
   private NoKeyboardReadObserver _noObserver;
   private KeyboardReadObserver   _observer;

   private void place(AltoKey key, int word, int bit) {
      _wordOf[key.getValue()] = word;
      _bitOf[key.getValue()]  = bit;
   }

   private short maskOf(AltoKey key) {
      return Word16.shiftRight(Word16.fromInt(Word16.SIGN_BIT), _bitOf[key.getValue()]);
   }

   public Keyboard() {
      _noObserver = new NoKeyboardReadObserver();
      _observer   = _noObserver;
      for (int word = 0; word < Keyboard.WORDS; word++) {
         _depressed[word] = (short) 0;
      }
      place(AltoKey.DIGIT_5, 0, 0);
      place(AltoKey.DIGIT_4, 0, 1);
      place(AltoKey.DIGIT_6, 0, 2);
      place(AltoKey.E, 0, 3);
      place(AltoKey.DIGIT_7, 0, 4);
      place(AltoKey.D, 0, 5);
      place(AltoKey.U, 0, 6);
      place(AltoKey.V, 0, 7);
      place(AltoKey.DIGIT_0, 0, 8);
      place(AltoKey.K, 0, 9);
      place(AltoKey.MINUS, 0, 10);
      place(AltoKey.P, 0, 11);
      place(AltoKey.SLASH, 0, 12);
      place(AltoKey.BACKSLASH, 0, 13);
      place(AltoKey.LF, 0, 14);
      place(AltoKey.BS, 0, 15);
      place(AltoKey.DIGIT_3, 1, 0);
      place(AltoKey.DIGIT_2, 1, 1);
      place(AltoKey.W, 1, 2);
      place(AltoKey.Q, 1, 3);
      place(AltoKey.S, 1, 4);
      place(AltoKey.A, 1, 5);
      place(AltoKey.DIGIT_9, 1, 6);
      place(AltoKey.I, 1, 7);
      place(AltoKey.X, 1, 8);
      place(AltoKey.O, 1, 9);
      place(AltoKey.L, 1, 10);
      place(AltoKey.COMMA, 1, 11);
      place(AltoKey.QUOTE, 1, 12);
      place(AltoKey.RIGHT_BRACKET, 1, 13);
      place(AltoKey.BLANK_MIDDLE, 1, 14);
      place(AltoKey.BLANK_TOP, 1, 15);
      place(AltoKey.DIGIT_1, 2, 0);
      place(AltoKey.ESC, 2, 1);
      place(AltoKey.TAB, 2, 2);
      place(AltoKey.F, 2, 3);
      place(AltoKey.CTRL, 2, 4);
      place(AltoKey.C, 2, 5);
      place(AltoKey.J, 2, 6);
      place(AltoKey.B, 2, 7);
      place(AltoKey.Z, 2, 8);
      place(AltoKey.SHIFT_LEFT, 2, 9);
      place(AltoKey.PERIOD, 2, 10);
      place(AltoKey.SEMICOLON, 2, 11);
      place(AltoKey.RETURN, 2, 12);
      place(AltoKey.ARROW, 2, 13);
      place(AltoKey.DEL, 2, 14);
      place(AltoKey.R, 3, 0);
      place(AltoKey.T, 3, 1);
      place(AltoKey.G, 3, 2);
      place(AltoKey.Y, 3, 3);
      place(AltoKey.H, 3, 4);
      place(AltoKey.DIGIT_8, 3, 5);
      place(AltoKey.N, 3, 6);
      place(AltoKey.M, 3, 7);
      place(AltoKey.LOCK, 3, 8);
      place(AltoKey.SPACE, 3, 9);
      place(AltoKey.LEFT_BRACKET, 3, 10);
      place(AltoKey.PLUS, 3, 11);
      place(AltoKey.SHIFT_RIGHT, 3, 12);
      place(AltoKey.BLANK_BOTTOM, 3, 13);
   }

   // public Keyboard(final Keyboard unused1) { /* no implementation */ }

   // public final Keyboard operator=(final Keyboard unused1) { /* no implementation */ }

   public final void connect(KeyboardReadObserver observer) {
      _observer = observer;
   }

   public final int wordOf(AltoKey key) {
      return _wordOf[key.getValue()];
   }

   public static boolean isKBDAD(int address) {
      return address >= Keyboard.KBDAD && address < Keyboard.KBDAD + Keyboard.WORDS;
   }

   public final short read(int address) {
      final int word = address - Keyboard.KBDAD;
      _observer.keyboardWordRead(word);
      return Word16.complement(_depressed[word]);
   }

   public final void press(AltoKey key) {
      final int word = wordOf(key);
      _depressed[word] = Word16.fromInt(_depressed[word] & 0xFFFF | maskOf(key) & 0xFFFF);
   }

   public final void release(AltoKey key) {
      final int word = wordOf(key);
      _depressed[word] = Word16.fromInt(_depressed[word] & 0xFFFF & ~(maskOf(key) & 0xFFFF));
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openBlock("depressed");
      for (int word = 0; word < Keyboard.WORDS; word++) {
         writer.appendWord(_depressed[word]);
      }
      writer.closeBlock();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openBlock("depressed", Keyboard.WORDS);
      for (int word = 0; word < Keyboard.WORDS; word++) {
         _depressed[word] = reader.nextWord(_depressed[word]);
      }
      reader.closeBlock();
   }

   public void dispose() {
   }

}
