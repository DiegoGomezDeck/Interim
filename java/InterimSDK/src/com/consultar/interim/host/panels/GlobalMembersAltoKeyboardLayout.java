package com.consultar.interim.host.panels;

import com.consultar.interim.input.AltoKey;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

class GlobalMembersAltoKeyboardLayout {

   static final double KEY           = 1;
   static final double WIDE_KEY      = 2;
   static final double DIGITS_COLUMN = 1;
   static final double TAB_COLUMN    = 1.0 / 3;
   static final double CTRL_COLUMN   = 2.0 / 3;
   static final double LOCK_COLUMN   = 0;
   static final double SPACE_COLUMN  = 11.0 / 3;
   static final double SPACE_WIDTH   = 9;
   static final int    ABORT_ROW     = 4;
   static final double ABORT_WIDTH   = 3.5;
   static final double ABORT_COLUMN  = AltoKeyboardLayout.COLUMNS - GlobalMembersAltoKeyboardLayout.ABORT_WIDTH;

   static void addKeys(List<AltoKeyCap> keyCaps, int row, double firstColumn, final List<LabelledKey> keys) {
      double column = firstColumn;
      for (final LabelledKey key : keys) {
         keyCaps.add(new AltoKeyCap(key.key(), key.label(), row, column, key.width()));
         column += key.width();
      }
   }

   static List<AltoKeyCap> microswitchKeyCaps() {
      ArrayList<AltoKeyCap> keyCaps = new ArrayList<>();
      GlobalMembersAltoKeyboardLayout
            .addKeys(keyCaps, 0, GlobalMembersAltoKeyboardLayout.DIGITS_COLUMN,
                     new ArrayList<>(Arrays.asList(new LabelledKey(AltoKey.ESC, "ESC", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_1, "!\n1", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_2, "@\n2", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_3, "#\n3", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_4, "$\n4", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_5, "%\n5", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_6, "~\n6", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_7, "&\n7", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_8, "*\n8", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_9, "(\n9", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DIGIT_0, ")\n0", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.MINUS, "-", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.PLUS, "+\n=", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.BACKSLASH, "|\n\\", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.LF, "LF", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.DEL, "DEL", GlobalMembersAltoKeyboardLayout.KEY))));
      GlobalMembersAltoKeyboardLayout
            .addKeys(keyCaps, 1, GlobalMembersAltoKeyboardLayout.TAB_COLUMN,
                     new ArrayList<>(Arrays.asList(new LabelledKey(AltoKey.TAB, "TAB", GlobalMembersAltoKeyboardLayout.WIDE_KEY),
                                                   new LabelledKey(AltoKey.Q, "Q", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.W, "W", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.E, "E", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.R, "R", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.T, "T", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.Y, "Y", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.U, "U", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.I, "I", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.O, "O", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.P, "P", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.LEFT_BRACKET, "{\n[", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.RIGHT_BRACKET, "}\n]", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.ARROW, "\u2191\n\u2190", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.BS, "BS", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.BLANK_TOP, "", GlobalMembersAltoKeyboardLayout.KEY))));
      GlobalMembersAltoKeyboardLayout
            .addKeys(keyCaps, 2, GlobalMembersAltoKeyboardLayout.CTRL_COLUMN,
                     new ArrayList<>(Arrays.asList(new LabelledKey(AltoKey.CTRL, "CTRL", GlobalMembersAltoKeyboardLayout.WIDE_KEY),
                                                   new LabelledKey(AltoKey.A, "A", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.S, "S", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.D, "D", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.F, "F", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.G, "G", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.H, "H", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.J, "J", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.K, "K", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.L, "L", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.SEMICOLON, ":\n;", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.QUOTE, "\"\n'", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.RETURN, "RETURN", GlobalMembersAltoKeyboardLayout.WIDE_KEY),
                                                   new LabelledKey(AltoKey.BLANK_MIDDLE, "", GlobalMembersAltoKeyboardLayout.KEY))));
      GlobalMembersAltoKeyboardLayout
            .addKeys(keyCaps, 3, GlobalMembersAltoKeyboardLayout.LOCK_COLUMN,
                     new ArrayList<>(Arrays.asList(new LabelledKey(AltoKey.LOCK, "LOCK", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.SHIFT_LEFT, "SHIFT", GlobalMembersAltoKeyboardLayout.WIDE_KEY),
                                                   new LabelledKey(AltoKey.Z, "Z", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.X, "X", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.C, "C", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.V, "V", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.B, "B", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.N, "N", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.M, "M", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.COMMA, "<\n,", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.PERIOD, ">\n.", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.SLASH, "?\n/", GlobalMembersAltoKeyboardLayout.KEY),
                                                   new LabelledKey(AltoKey.SHIFT_RIGHT, "SHIFT", GlobalMembersAltoKeyboardLayout.WIDE_KEY),
                                                   new LabelledKey(AltoKey.BLANK_BOTTOM, "SWAT", GlobalMembersAltoKeyboardLayout.KEY))));
      GlobalMembersAltoKeyboardLayout
            .addKeys(keyCaps, 4, GlobalMembersAltoKeyboardLayout.SPACE_COLUMN,
                     new ArrayList<>(Arrays.asList(new LabelledKey(AltoKey.SPACE, "", GlobalMembersAltoKeyboardLayout.SPACE_WIDTH))));
      return keyCaps;
   }

   static final ArrayList<AltoKeyCap> KEY_CAPS    = new ArrayList<>(GlobalMembersAltoKeyboardLayout.microswitchKeyCaps());
   static final ArrayList<AltoKey>    ABORT_CHORD = new ArrayList<>(Arrays.asList(AltoKey.SHIFT_LEFT, AltoKey.BLANK_BOTTOM));

}
