package com.consultar.interim.javadesktop;

import java.awt.image.*;
import com.consultar.interim.display.*;
import com.consultar.interim.host.screen.*;

public class ScreenImage_JavaDesktop {

   private static final int BYTE_BITS = 8;

   private final BufferedImage _image = new BufferedImage(FrameBuffer.WIDTH, FrameBuffer.HEIGHT, BufferedImage.TYPE_BYTE_BINARY);
   private final byte[]        _bytes = ((DataBufferByte) _image.getRaster().getDataBuffer()).getData();

   public BufferedImage image() {
      return _image;
   }

   public void paint(final AltoScreen screen) {
      int next = 0;
      for (int scanline = 0; scanline < screen.height(); scanline++) {
         for (int word = 0; word < screen.scanlineWords(); word++) {
            final int white = ~screen.word(scanline, word);
            _bytes[next++] = (byte) (white >> BYTE_BITS);
            _bytes[next++] = (byte) white;
         }
      }
   }

}
