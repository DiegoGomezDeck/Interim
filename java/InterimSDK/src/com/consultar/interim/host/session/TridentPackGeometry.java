package com.consultar.interim.host.session;

import com.consultar.interim.disk.PackGeometry;
import com.consultar.interim.shared.BlankTridentPack;
import java.util.Objects;

public class TridentPackGeometry {

   private static boolean endsWith(final String text, final String ending) {
      return text.length() >= ending.length() && Objects.equals(text.substring(text.length() - ending.length()), ending);
   }

   private static PackGeometry ofImage(final String path) {
      if (TridentPackGeometry.endsWith(path, ".dsk80")) {
         return PackGeometry.T80;
      }
      if (TridentPackGeometry.endsWith(path, ".dsk300")) {
         return PackGeometry.T300;
      }
      throw new IllegalArgumentException("neither a .dsk80 nor a .dsk300 Trident pack image " + path);
   }

   public static PackGeometry of(final String source) {
      return BlankTridentPack.isNamed(source) ? BlankTridentGeometry.named(source) : TridentPackGeometry.ofImage(source);
   }

   public void dispose() {
   }

}
