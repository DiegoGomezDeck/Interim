package com.consultar.interim.shared;

import java.util.ArrayList;

public class RoomLane {

   private ArrayList<Integer> _machines;
   private boolean            _onTheRoomCable;

   public RoomLane(int machine, boolean onTheRoomCable) {
      _machines       = new ArrayList<>();
      _onTheRoomCable = onTheRoomCable;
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

   public final boolean isOnTheRoomCable() {
      return _onTheRoomCable;
   }

   public void dispose() {
   }

}
