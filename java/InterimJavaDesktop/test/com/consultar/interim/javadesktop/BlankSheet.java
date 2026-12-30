package com.consultar.interim.javadesktop;

import com.consultar.interim.dover.*;

class BlankSheet {

   private static final int SPRUCE_BITS_PER_INCH = 384;

   static PrintedPage printed() {
      return at(SPRUCE_BITS_PER_INCH);
   }

   static PrintedPage at(final int bitsPerInch) {
      final PrintedPage page = new PrintedPage();
      page.setBitsPerInch(bitsPerInch);
      return page;
   }

}
