package com.consultar.interim.host.session;

import com.consultar.interim.system.AltoSystem;
import java.util.Objects;

public class SystemName {

   public static AltoSystem named(final String name) {
      if (Objects.equals(name, "Alto I")) {
         return GlobalMembersSystemName.ALTO_I;
      }
      if (Objects.equals(name, "Alto II XM")) {
         return GlobalMembersSystemName.ALTO_II_XM;
      }
      throw new IllegalArgumentException("no " + name + ": it is Alto I or Alto II XM");
   }

   public void dispose() {
   }

}
