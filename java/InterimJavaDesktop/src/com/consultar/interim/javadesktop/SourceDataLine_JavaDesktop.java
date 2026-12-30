package com.consultar.interim.javadesktop;

import javax.sound.sampled.*;

public class SourceDataLine_JavaDesktop implements PCMLine_JavaDesktop {

   private static final int BUFFER_FRAMES = 4096;

   private final SourceDataLine _line;

   private SourceDataLine_JavaDesktop(final SourceDataLine line) {
      _line = line;
   }

   private static SourceDataLine lineFor(final AudioFormat format) throws LineUnavailableException {
      try {
         return AudioSystem.getSourceDataLine(format);
      }
      catch (final IllegalArgumentException | SecurityException noLine) {
         throw new LineUnavailableException(noLine.getMessage());
      }
   }

   public static PCMLine_JavaDesktop opened(final AudioFormat format) throws LineUnavailableException {
      final SourceDataLine line = lineFor(format);
      line.open(format, BUFFER_FRAMES * format.getFrameSize());
      line.start();
      return new SourceDataLine_JavaDesktop(line);
   }

   @Override
   public void write(final byte[] bytes, final int length) {
      _line.write(bytes, 0, length);
   }

   @Override
   public void close() {
      _line.close();
   }

}
