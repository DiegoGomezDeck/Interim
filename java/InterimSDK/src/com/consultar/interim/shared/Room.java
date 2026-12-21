package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class Room {

   private final String                 _name;
   private final String                 _description;
   private final ArrayList<RoomMachine> _machines;

   private Room(final String name, final String description, final List<RoomMachine> machines) {
      _name        = name;
      _description = description;
      _machines    = new ArrayList<>(machines);
   }

   private static RoomMachine machineOf(final RoomPlan plan, int index, RunCatalogue catalogue) {
      final PlannedMachine planned = plan.machine(index);
      final String         file    = JSONFileName.fileOf(planned.run());
      if (!catalogue.hasFile(file)) {
         throw new IllegalArgumentException("the room " + plan.file() + " says machine " + String.valueOf(index + 1) + "'s run \"" + planned.run()
               + "\": it names a run, and there is no run " + file);
      }
      return new RoomMachine(planned.label(), planned.runAsPlanned(catalogue.runOfFile(file)));
   }

   private static List<RoomMachine> oneMachineOn(final Run run) {
      ArrayList<RoomMachine> machines = new ArrayList<>();
      machines.add(new RoomMachine(run.name(), run));
      return machines;
   }

   public Room(final Run run) {
      _name        = run.name();
      _description = run.description();
      _machines    = new ArrayList<>(Room.oneMachineOn(run));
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

   public void dispose() {
   }

}
