package com.consultar.interim.host.screen;

public interface AltoScreen {

   void dispose();

   int width();

   int height();

   int scanlineWords();

   short word(int scanline, int word);

}
