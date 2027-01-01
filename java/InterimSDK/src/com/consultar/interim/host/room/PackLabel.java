package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import com.consultar.interim.shared.SharedConversions;

public class PackLabel {

   private static final double LARGEST           = 11;
   private static final double SMALLEST          = 8;
   private static final double WIDTH_OF_A_LETTER = 0.56;
   private static final double SIDES             = 8;
   private static final double EDGES             = 3;

   private String   _text;
   private PageRect _place;
   private double   _letterSize;

   private PackLabel(final String text, final PageRect place, double letterSize) {
      _text       = text;
      _place      = place;
      _letterSize = letterSize;
   }

   private static double widthOfTheLettersOf(final String text) {
      return SharedConversions.toInt(text.length()) * PackLabel.WIDTH_OF_A_LETTER;
   }

   public static PackLabel none() {
      return new PackLabel("", new PageRect(0, 0, 0, 0), 0);
   }

   public static PackLabel on(final PageRect glass, final String pack) {
      if (pack.isEmpty()) {
         return PackLabel.none();
      }
      final double size = Math
            .min(PackLabel.LARGEST,
                 Math.min(glass.height() - PackLabel.EDGES, (glass.width() - PackLabel.SIDES) / PackLabel.widthOfTheLettersOf(pack)));
      if (size < PackLabel.SMALLEST) {
         return PackLabel.none();
      }
      final double width  = PackLabel.widthOfTheLettersOf(pack) * size + PackLabel.SIDES;
      final double height = size + PackLabel.EDGES;
      return new PackLabel(pack, new PageRect(glass.midX() - width / 2, glass.midY() - height / 2, width, height), size);
   }

   public final boolean isShown() {
      return !_text.isEmpty();
   }

   public final String text() {
      return _text;
   }

   public final PageRect place() {
      return _place;
   }

   public final double letterSize() {
      return _letterSize;
   }

   public void dispose() {
   }

}
