package com.consultar.interim.host.panels;

import com.consultar.interim.input.KeysetKey;

public class KeysetLayout {

   private static final double SPACING           = 8;
   private static final double CLOSE_SIZE        = 44;
   private static final double WIDE_FOR_ITS_KEYS = 2;

   private final PageRect        _area;
   private final ButtonRowLayout _row;

   private static boolean isWide(final PageRect area) {
      return area.width() > KeysetLayout.WIDE_FOR_ITS_KEYS * area.height();
   }

   private static PageRect besideTheCloseButton(final PageRect area) {
      final double taken = KeysetLayout.SPACING + KeysetLayout.CLOSE_SIZE;
      return new PageRect(area.minX() + taken, area.minY(), area.width() - taken, area.height());
   }

   private static PageRect underTheCloseButton(final PageRect area) {
      final double taken = KeysetLayout.SPACING + KeysetLayout.CLOSE_SIZE;
      return new PageRect(area.minX(), area.minY() + taken, area.width(), area.height() - taken);
   }

   public static final int KEYS = 5;

   public KeysetLayout(final PageRect area) {
      _area = area;
      _row  = new ButtonRowLayout(KeysetLayout.isWide(area) ? KeysetLayout.besideTheCloseButton(area) : KeysetLayout.underTheCloseButton(area),
            KeysetLayout.KEYS, KeysetLayout.SPACING);
   }

   public final PageRect closeFrame() {
      final double top = KeysetLayout.isWide(_area) ? (_area.height() - KeysetLayout.CLOSE_SIZE) / 2 : KeysetLayout.SPACING;
      return new PageRect(_area.minX() + KeysetLayout.SPACING, _area.minY() + top, KeysetLayout.CLOSE_SIZE, KeysetLayout.CLOSE_SIZE);
   }

   public final PageRect frameOf(KeysetKey key) {
      return _row.frameOf(key.getValue());
   }

   public final KeysetKey keyAt(final PagePoint point) {
      final Integer column = _row.columnAt(point);
      if (column == null) {
         return null;
      }
      return KeysetKey.forValue(column);
   }

   public void dispose() {
   }

}
