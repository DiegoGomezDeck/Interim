package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class Room {

   private static final int     NO_CABLE_LANE      = -1;
   private static final boolean ON_THE_ROOM_CABLE  = true;
   private static final boolean OFF_THE_ROOM_CABLE = false;

   private final String                 _name;
   private final String                 _description;
   private final String                 _screenshot;
   private final ArrayList<RoomMachine> _machines;
   private final ArrayList<RoomLane>    _lanes;

   private Room(final String name, final String description, final String screenshot, final List<RoomMachine> machines) {
      _name        = name;
      _description = description;
      _screenshot  = screenshot;
      _machines    = new ArrayList<>(machines);
      _lanes       = new ArrayList<>(Room.lanesOf(machines));
   }

   private static String screenshotOf(final RoomPlan plan, final List<RoomMachine> machines) {
      if (!plan.screenshot().isEmpty()) {
         return plan.screenshot();
      }
      return machines.get(SharedConversions.toIndex(0)).run().screenshot();
   }

   private static void refuseSharedHostAddresses(final RoomPlan plan) {
      for (int index = 0; index < plan.size(); index++) {
         for (int earlier = 0; earlier < index; earlier++) {
            if (Room.shareAHostAddress(plan.machine(earlier), plan.machine(index))) {
               throw new IllegalArgumentException("the room " + plan.file() + " says machine " + String.valueOf(index + 1) + "'s hostAddress \""
                     + HostAddress.textOf(plan.machine(index).hostAddress()) + "\", which machine " + String.valueOf(earlier + 1)
                     + " has: each Alto on the room's cable has a host address of its own");
            }
         }
      }
   }

   private static boolean shareAHostAddress(final PlannedMachine one, final PlannedMachine other) {
      return one.hasHostAddress() && other.hasHostAddress() && one.hostAddress() == other.hostAddress();
   }

   private static RoomMachine machineOf(final RoomPlan plan, int index, RunCatalogue catalogue) {
      final PlannedMachine planned = plan.machine(index);
      final String         file    = JSONFileName.fileOf(planned.run());
      if (!catalogue.hasFile(file)) {
         throw new IllegalArgumentException("the room " + plan.file() + " says machine " + String.valueOf(index + 1) + "'s run \"" + planned.run()
               + "\": it names a run, and there is no run " + file);
      }
      return new RoomMachine(planned.label(), planned.runAsPlanned(catalogue.runOfFile(file)).onBackground(plan.background()),
            planned.hasHostAddress());
   }

   private static List<RoomMachine> oneMachineOn(final Run run) {
      ArrayList<RoomMachine> machines = new ArrayList<>();
      machines.add(new RoomMachine(run.name(), run, Room.OFF_THE_ROOM_CABLE));
      return machines;
   }

   private static List<RoomLane> lanesOf(final List<RoomMachine> machines) {
      ArrayList<RoomLane> lanes     = new ArrayList<>();
      int                 cableLane = Room.NO_CABLE_LANE;
      for (int index = 0; index < SharedConversions.toInt(machines.size()); index++) {
         if (!machines.get(SharedConversions.toIndex(index)).isOnTheRoomCable()) {
            lanes.add(new RoomLane(index, Room.OFF_THE_ROOM_CABLE));
         }
         else if (cableLane == Room.NO_CABLE_LANE) {
            cableLane = SharedConversions.toInt(lanes.size());
            lanes.add(new RoomLane(index, Room.ON_THE_ROOM_CABLE));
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
      _screenshot  = run.screenshot();
      _machines    = new ArrayList<>(Room.oneMachineOn(run));
      _lanes       = new ArrayList<>(Room.lanesOf(_machines));
   }

   public static Room of(final RoomPlan plan, RunCatalogue catalogue) {
      Room.refuseSharedHostAddresses(plan);
      ArrayList<RoomMachine> machines = new ArrayList<>();
      for (int index = 0; index < plan.size(); index++) {
         machines.add(Room.machineOf(plan, index, catalogue));
      }
      return new Room(plan.name(), plan.description(), Room.screenshotOf(plan, machines), machines);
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

   public final Background background() {
      return machine(0).run().background();
   }

   public final String screenshot() {
      return _screenshot;
   }

   public final boolean hasScreenshotIn(final String restricted, ResourceFiles files) {
      return !_screenshot.isEmpty() && RestrictedPath.isIn(restricted, _screenshot, files);
   }

   public final String screenshotIn(final String restricted) {
      return RestrictedPath.in(restricted, _screenshot);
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
