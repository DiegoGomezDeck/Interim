package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.room.*;

class MachineFocusSpy implements MachineFocus {

   final List<String> calls = new ArrayList<>();

   @Override
   public void dispose() {
   }

   @Override
   public void focus(final int machine) {
      calls.add("focus " + machine);
   }

   @Override
   public void overview() {
      calls.add("overview");
   }

}
