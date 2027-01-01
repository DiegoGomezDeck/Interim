package com.consultar.interim.host.session;

import com.consultar.interim.input.AltoKey;
import com.consultar.interim.shared.BootKeyNames;

public class BootKeyName {

   public static AltoKey named(final String name) {
      if (!BootKeyNames.isNamed(name)) {
         throw new IllegalArgumentException("no " + name + ": it is not a key that a boot reads");
      }
      return AltoKey.forValue(BootKeyNames.indexOf(name));
   }

   public void dispose() {
   }

}
