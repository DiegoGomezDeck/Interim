package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class Room {

   private static final int NO_CABLE_LANE = -1;

   private final String                 _name;
   private final String                 _description;
   private final ArrayList<RoomMachine> _machines;
   private final ArrayList<RoomLane>    _lanes;

   private Room(final String name, final String description, final List<RoomMachine> machines) {
      _name        = name;
      _description = description;
      _machines    = new ArrayList<>(machines);
      _lanes       = new ArrayList<>(Room.lanesOf(machines));
   }

   private static RoomMachine machineOf(final RoomPlan plan, int index, RunCatalogue catalogue) {
      final PlannedMachine planned = plan.machine(index);
      final String         file    = JSONFileName.fileOf(planned.run());
      if (!catalogue.hasFile(file)) {
         throw new IllegalArgumentException("the room " + plan.file() + " says machine " + String.valueOf(index + 1) + "'s run \"" + planned.run()
               + "\": it names a run, and there is no run " + file);
      }
      return new RoomMachine(planned.label(), planned.runAsPlanned(catalogue.runOfFile(file)), planned.hasHostAddress());
   }

   private static List<RoomMachine> oneMachineOn(final Run run) {
      ArrayList<RoomMachine> machines       = new ArrayList<>();
      final boolean          onTheRoomCable = false;
      machines.add(new RoomMachine(run.name(), run, onTheRoomCable));
      return machines;
   }

   private static List<RoomLane> lanesOf(final List<RoomMachine> machines) {
      ArrayList<RoomLane> lanes     = new ArrayList<>();
      int                 cableLane = Room.NO_CABLE_LANE;
      for (int index = 0; index < SharedConversions.toInt(machines.size()); index++) {
         if (!machines.get(SharedConversions.toIndex(index)).isOnTheRoomCable()) {
            lanes.add(new RoomLane(index));
         }
         else if (cableLane == Room.NO_CABLE_LANE) {
            cableLane = SharedConversions.toInt(lanes.size());
            lanes.add(new RoomLane(index));
         }
         else {
            lanes.get(SharedConversions.toIndex(cableLane)).add(index);
         }
      }
      return lanes;
   }

   public Room(final Run run) {
      _name        = run.name();
      _description = run.description();
      _machines    = new ArrayList<>(Room.oneMachineOn(run));
      _lanes       = new ArrayList<>(Room.lanesOf(_machines));
   }

   public static Room of(final RoomPlan plan, RunCatalogue catalogue) {
      ArrayList<RoomMachine> machines = new ArrayList<>();
      for (int index = 0; index < plan.size(); index++) {
         machines.add(Room.machineOf(plan, index, catalogue));
      }
      return new Room(plan.name(), plan.description(), machines);
   }

   public final String name() {
      return _name;
   }

   public final String description() {
      return _description;
   }

   @Override
   public String toString() {
      return description();
   }

   public final int size() {
      return SharedConversions.toInt(_machines.size());
   }

   public final RoomMachine machine(int index) {
      return _machines.get(SharedConversions.toIndex(index));
   }

   public final List<RoomLane> lanes() {
      return _lanes;
   }

   public final boolean isAvailableIn(final String restricted, ResourceFiles files) {
      for (int index = 0; index < size(); index++) {
         if (!machine(index).run().isAvailableIn(restricted, files)) {
            return false;
         }
      }
      return true;
   }

   public void dispose() {
   }

}
