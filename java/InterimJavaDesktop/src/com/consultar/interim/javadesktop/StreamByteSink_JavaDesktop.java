package com.consultar.interim.javadesktop;

import java.io.*;
import com.consultar.interim.host.printing.*;

public class StreamByteSink_JavaDesktop implements ByteSink {

   private final OutputStream _stream;

   public StreamByteSink_JavaDesktop(final OutputStream stream) {
      _stream = stream;
   }

   @Override
   public void dispose() {
   }

   @Override
   public void add(final int value) {
      try {
         _stream.write(value);
      }
      catch (final IOException unwritten) {
         throw new UncheckedIOException(unwritten);
      }
   }

}
