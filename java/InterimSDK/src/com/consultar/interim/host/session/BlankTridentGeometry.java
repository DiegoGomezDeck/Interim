package com.consultar.interim.host.session;

import com.consultar.interim.disk.PackGeometry;
import com.consultar.interim.shared.BlankTridentPack;
import java.util.Objects;

public class BlankTridentGeometry {

   public static PackGeometry named(final String name) {
      if (Objects.equals(name, BlankTridentPack.T80)) {
         return PackGeometry.T80;
      }
      if (Objects.equals(name, BlankTridentPack.T300)) {
         return PackGeometry.T300;
      }
      throw new IllegalArgumentException(
            "no blank Trident pack is named " + name + ": it is \"" + BlankTridentPack.T80 + "\" or \"" + BlankTridentPack.T300 + "\"");
   }

   public void dispose() {
   }

}
