package com.consultar.interim.host.screen;

import com.consultar.interim.display.FrameBuffer;

public class FrameBufferScreen implements AltoScreen {

   private final FrameBuffer _frame;

   public FrameBufferScreen(FrameBuffer frame) {
      _frame = frame;
   }

   @Override
   public int width() {
      return FrameBuffer.WIDTH;
   }

   @Override
   public int height() {
      return FrameBuffer.HEIGHT;
   }

   @Override
   public int scanlineWords() {
      return FrameBuffer.SCANLINE_WORDS;
   }

   @Override
   public short word(int scanline, int word) {
      return _frame.word(scanline, word);
   }

   public void dispose() {
   }

}
