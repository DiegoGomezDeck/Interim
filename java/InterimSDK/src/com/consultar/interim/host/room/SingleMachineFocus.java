package com.consultar.interim.host.room;

import com.consultar.interim.audio.AudioSink;
import java.util.ArrayList;
import java.util.List;

public class SingleMachineFocus extends RoomFocus {

   private static List<FocusableMachine> only(FocusableMachine machine) {
      ArrayList<FocusableMachine> machines = new ArrayList<>();
      machines.add(machine);
      return machines;
   }

   public SingleMachineFocus(FocusableMachine machine, AudioSink speaker) {
      super(SingleMachineFocus.only(machine), speaker, machine);
   }

}
