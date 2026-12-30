package com.consultar.interim.host.panels;

import com.consultar.interim.input.AltoKey;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class AltoKeyboardLayout {

   private static final double SPACING = 4;

   private final PageRect _area;

   private static AltoKeyCap keyCapOf(AltoKey key) {
      for (final AltoKeyCap keyCap : AltoKeyboardLayout.keyCaps()) {
         if (keyCap.key == key) {
            return keyCap;
         }
      }
      return AltoKeyboardLayout.keyCaps().get(0);
   }

   private double rowHeight() {
      return (_area.height() - AltoKeyboardLayout.SPACING) / AltoKeyboardLayout.ROWS;
   }

   private PageRect frameOf(final AltoKeyCap keyCap) {
      return frameAt(keyCap.row, keyCap.column, keyCap.width);
   }

   private PageRect frameAt(int row, double column, double width) {
      return new PageRect(_area.minX() + AltoKeyboardLayout.SPACING + column * keyWidth(),
            _area.minY() + AltoKeyboardLayout.SPACING + row * rowHeight(), width * keyWidth() - AltoKeyboardLayout.SPACING,
            rowHeight() - AltoKeyboardLayout.SPACING);
   }

   public static final int    ROWS    = 5;
   public static final double COLUMNS = 52.0 / 3;

   public AltoKeyboardLayout(final PageRect area) {
      _area = area;
   }

   public final double keyWidth() {
      return (_area.width() - AltoKeyboardLayout.SPACING) / AltoKeyboardLayout.COLUMNS;
   }

   public static List<AltoKeyCap> keyCaps() {
      return GlobalMembersAltoKeyboardLayout.KEY_CAPS;
   }

   public static List<AltoKey> abortChord() {
      return GlobalMembersAltoKeyboardLayout.ABORT_CHORD;
   }

   public final PageRect frameOf(AltoKey key) {
      return frameOf(AltoKeyboardLayout.keyCapOf(key));
   }

   public final PageRect abortFrame() {
      return frameAt(GlobalMembersAltoKeyboardLayout.ABORT_ROW, GlobalMembersAltoKeyboardLayout.ABORT_COLUMN,
                     GlobalMembersAltoKeyboardLayout.ABORT_WIDTH);
   }

   public final AltoKey keyAt(final PagePoint point) {
      for (final AltoKeyCap keyCap : AltoKeyboardLayout.keyCaps()) {
         if (frameOf(keyCap).contains(point)) {
            return keyCap.key;
         }
      }
      return null;
   }

   public final List<AltoKey> keysAt(final PagePoint point) {
      if (abortFrame().contains(point)) {
         return new ArrayList<>(AltoKeyboardLayout.abortChord());
      }
      final AltoKey key = keyAt(point);
      if (key == null) {
         return new ArrayList<>();
      }
      return new ArrayList<>(Arrays.asList(key));
   }

   public void dispose() {
   }

}
