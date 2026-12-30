package com.consultar.interim.javadesktop;

import java.awt.image.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.printing.*;

public final class SheetThumbnail_JavaDesktop {

   private static final int ROW_STEP  = 4;
   private static final int BYTE_BITS = 8;
   private static final int HIGHEST   = 0x80;
   private static final int WHITE     = 0xFF;

   private SheetThumbnail_JavaDesktop() {
   }

   public static BufferedImage of(final PrintedPage sheet, final int height) {
      final int           width     = (int) Math.round(height * (double) SheetPixels.WIDTH / SheetPixels.HEIGHT);
      final int[]         inked     = new int[width * height];
      final int[]         looked    = new int[width * height];
      final BufferedImage thumbnail = new BufferedImage(width, height, BufferedImage.TYPE_BYTE_GRAY);
      for (int row = 0; row < SheetPixels.HEIGHT; row += ROW_STEP) {
         lookAtTheRow(sheet, row, width, (row * height / SheetPixels.HEIGHT) * width, inked, looked);
      }
      for (int place = 0; place < inked.length; place++) {
         thumbnail.getRaster().setSample(place % width, place / width, 0, lightnessOf(inked[place], looked[place]));
      }
      return thumbnail;
   }

   private static void lookAtTheRow(final PrintedPage sheet, final int row, final int width, final int rowStart, final int[] inked, final int[] looked) {
      for (int rowByte = 0; rowByte < SheetPixels.ROW_BYTES; rowByte++) {
         final int pixels = SheetPixels.byteAt(sheet, row, rowByte);
         for (int bit = 0; bit < BYTE_BITS; bit++) {
            final int place = rowStart + Math.min(width - 1, ((rowByte * BYTE_BITS) + bit) * width / SheetPixels.WIDTH);
            looked[place]++;
            if ((pixels & (HIGHEST >> bit)) == 0) {
               inked[place]++;
            }
         }
      }
   }

   private static int lightnessOf(final int inked, final int looked) {
      return looked == 0 ? WHITE : WHITE - (WHITE * inked / looked);
   }

}
