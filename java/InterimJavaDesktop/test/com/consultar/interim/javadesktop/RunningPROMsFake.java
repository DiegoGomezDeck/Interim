package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.cpu.*;

class RunningPROMsFake implements PROMImages {

   private static final int          MICROCODE_WORDS = 1024;
   private static final int          CONSTANT_WORDS  = 256;
   private static final int          ALL_NIBBLE_BITS = 017;
   private static final List<String> MICROCODE       = List.of("U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62");

   @Override
   public void dispose() {
   }

   @Override
   public int size(final String prom) {
      return MICROCODE.contains(prom) ? MICROCODE_WORDS : CONSTANT_WORDS;
   }

   @Override
   public int read(final String prom, final int address) {
      return MICROCODE.contains(prom) ? ALL_NIBBLE_BITS : 0;
   }

}
