package com.consultar.interim.shared;

import java.util.ArrayList;

public class RoomLane {

   private ArrayList<Integer> _machines;

   public RoomLane(int machine) {
      _machines = new ArrayList<>();
      add(machine);
   }

   public final void add(int machine) {
      _machines.add(machine);
   }

   public final int size() {
      return SharedConversions.toInt(_machines.size());
   }

   public final int machine(int index) {
      return _machines.get(SharedConversions.toIndex(index));
   }

   public void dispose() {
   }

}
