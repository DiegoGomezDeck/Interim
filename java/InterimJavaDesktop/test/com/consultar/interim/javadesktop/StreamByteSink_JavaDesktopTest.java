package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import org.junit.jupiter.api.*;

class StreamByteSink_JavaDesktopTest {

   private static final class FullDisk extends OutputStream {

      @Override
      public void write(final int value) throws IOException {
         throw new IOException("full");
      }

   }

   @Test
   void eachByteGoesToItsStream() {
      final ByteArrayOutputStream      stream = new ByteArrayOutputStream();
      final StreamByteSink_JavaDesktop sink   = new StreamByteSink_JavaDesktop(stream);
      sink.add('%');
      sink.add(0xE2);
      assertArrayEquals(new byte[] { '%', (byte) 0xE2 }, stream.toByteArray());
   }

   @Test
   void aByteThatItsStreamDoesNotTakeIsAnError() {
      assertThrows(UncheckedIOException.class, () -> new StreamByteSink_JavaDesktop(new FullDisk()).add('%'));
   }

}
