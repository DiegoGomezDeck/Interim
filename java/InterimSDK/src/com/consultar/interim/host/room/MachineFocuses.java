package com.consultar.interim.host.room;

import java.util.ArrayList;
import java.util.Arrays;

public class MachineFocuses implements MachineFocus {

   private ArrayList<MachineFocus> _focuses;

   public MachineFocuses(MachineFocus first) {
      _focuses = new ArrayList<>(Arrays.asList(first));
   }

   public final void add(MachineFocus focus) {
      _focuses.add(focus);
   }

   @Override
   public void focus(int machine) {
      for (MachineFocus focus : _focuses) {
         focus.focus(machine);
      }
   }

   public void dispose() {
   }

}
