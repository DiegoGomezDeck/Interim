package com.consultar.interim.shared;

import java.util.Objects;

public class BlankTridentPack {

   public static final String T80  = "blank T-80";
   public static final String T300 = "blank T-300";

   public static boolean isNamed(final String name) {
      return Objects.equals(name, BlankTridentPack.T80) || Objects.equals(name, BlankTridentPack.T300);
   }

   public void dispose() {
   }

}
