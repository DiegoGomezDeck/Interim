package com.consultar.interim.host.session;

import com.consultar.interim.cpu.ControlMemoryConfiguration;
import java.util.Objects;

public class ControlRAMSize {

   public static ControlMemoryConfiguration named(final String size) {
      if (Objects.equals(size, "1K")) {
         return GlobalMembersControlRAMSize.ONE_K_RAM;
      }
      if (Objects.equals(size, "3K")) {
         return GlobalMembersControlRAMSize.THREE_K_RAM;
      }
      throw new IllegalArgumentException("no control RAM of " + size + ": it is 1K or 3K");
   }

   public void dispose() {
   }

}
