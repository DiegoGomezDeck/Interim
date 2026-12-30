package com.consultar.interim.host.session;

import com.consultar.interim.host.screen.AltoScreen;

public class PoweredScreen implements AltoScreen {

   private AltoScreen _screen;

   public PoweredScreen(AltoScreen screen) {
      _screen = screen;
   }

   public final void show(AltoScreen screen) {
      _screen = screen;
   }

   @Override
   public int width() {
      return _screen.width();
   }

   @Override
   public int height() {
      return _screen.height();
   }

   @Override
   public int scanlineWords() {
      return _screen.scanlineWords();
   }

   @Override
   public short word(int scanline, int word) {
      return _screen.word(scanline, word);
   }

   public void dispose() {
   }

}
