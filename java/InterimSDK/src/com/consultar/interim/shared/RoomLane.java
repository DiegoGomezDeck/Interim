package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class RoomLane {

   private ArrayList<Integer> _machines;
   private boolean            _onTheRoomCable;

   private RoomLane(final List<Integer> machines, boolean onTheRoomCable) {
      _machines       = new ArrayList<>(machines);
      _onTheRoomCable = onTheRoomCable;
   }

   public RoomLane(int machine, boolean onTheRoomCable) {
      this(new ArrayList<>(Arrays.asList(machine)), onTheRoomCable);
   }

   public final RoomLane with(int machine) {
      ArrayList<Integer> machines = new ArrayList<>(_machines);
      machines.add(machine);
      return new RoomLane(machines, _onTheRoomCable);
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
