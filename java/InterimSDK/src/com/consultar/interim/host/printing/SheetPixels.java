package com.consultar.interim.host.printing;

import com.consultar.interim.dover.PrintedPage;

public class SheetPixels {

   private static final int WORD_BITS = 16;
   private static final int BYTE_BITS = 8;
   private static final int ALL_WHITE = 0xFF;

   private static boolean isInk(final PrintedPage sheet, int row, int column) {
      final int bit = SheetPixels.HEIGHT - 1 - row;
      return column < SheetPixels.WIDTH
            && (sheet.word(column, bit / SheetPixels.WORD_BITS) & 0xFFFF & (0100000 >> (bit % SheetPixels.WORD_BITS))) != 0;
   }

   public static final int WIDTH     = PrintedPage.SCANLINES;
   public static final int HEIGHT    = PrintedPage.SCANLINE_WORDS * SheetPixels.WORD_BITS;
   public static final int ROW_BYTES = (SheetPixels.WIDTH + SheetPixels.BYTE_BITS - 1) / SheetPixels.BYTE_BITS;

   public static int byteAt(final PrintedPage sheet, int row, int rowByte) {
      int pixels = SheetPixels.ALL_WHITE;
      for (int bit = 0; bit < SheetPixels.BYTE_BITS; bit++) {
         if (SheetPixels.isInk(sheet, row, rowByte * SheetPixels.BYTE_BITS + bit)) {
            pixels &= ~(0x80 >> bit);
         }
      }
      return pixels;
   }

   public void dispose() {
   }

}
