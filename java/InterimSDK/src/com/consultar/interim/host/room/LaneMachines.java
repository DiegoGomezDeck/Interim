package com.consultar.interim.host.room;

import com.consultar.interim.shared.RoomLane;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class LaneMachines {

   public static List<SteppedMachine> stepped(final RoomLane lane, final List<SteppedMachine> roomMachines) {
      ArrayList<SteppedMachine> machines = new ArrayList<>();
      for (int index = 0; index < lane.size(); index++) {
         machines.add(roomMachines.get(SharedConversions.toIndex(lane.machine(index))));
      }
      return machines;
   }

   public static List<CycledMachine> cycled(final RoomLane lane, final List<CycledMachine> roomMachines) {
      ArrayList<CycledMachine> machines = new ArrayList<>();
      for (int index = 0; index < lane.size(); index++) {
         machines.add(roomMachines.get(SharedConversions.toIndex(lane.machine(index))));
      }
      return machines;
   }

   public void dispose() {
   }

}
