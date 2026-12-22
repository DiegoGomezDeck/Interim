package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class RoomJSON {

   private static final String NONE             = "";
   private static final String MACHINES         = "machines";
   private static final String RUN              = "run";
   private static final String LABEL            = "label";
   private static final String HOST_ADDRESS     = "hostAddress";
   private static final String LIST_OF_MACHINES = "it is a list of machines, each with a run and a label";

   private static FlatJSONObject objectOf(final String file, final String json) {
      try {
         return new FlatJSONObject(json);
      }
      catch (final IllegalArgumentException notJSON) {
         throw new IllegalArgumentException("the room " + file + " is not JSON (" + notJSON.getMessage() + ")");
      }
   }

   private static List<PlannedMachine> machines(final String file, final FlatJSONObject room) {
      if (RoomJSON.hasNoMachine(room)) {
         throw new IllegalArgumentException("the room " + file + " has no " + RoomJSON.MACHINES + ": " + RoomJSON.LIST_OF_MACHINES);
      }
      if (!room.isList(RoomJSON.MACHINES)) {
         throw new IllegalArgumentException(
               "the room " + file + " says " + RoomJSON.MACHINES + " " + room.said(RoomJSON.MACHINES) + ": " + RoomJSON.LIST_OF_MACHINES);
      }
      final List<FlatJSONObject> listed   = room.list(RoomJSON.MACHINES);
      ArrayList<PlannedMachine>  machines = new ArrayList<>();
      for (int index = 0; index < SharedConversions.toInt(listed.size()); index++) {
         machines.add(RoomJSON.machine(file, listed.get(SharedConversions.toIndex(index)), index));
      }
      return machines;
   }

   private static boolean hasNoMachine(final FlatJSONObject room) {
      return !room.has(RoomJSON.MACHINES) || (room.isList(RoomJSON.MACHINES) && room.list(RoomJSON.MACHINES).isEmpty());
   }

   private static PlannedMachine machine(final String file, final FlatJSONObject machine, int index) {
      if (!machine.hasText(RoomJSON.RUN) || !machine.hasText(RoomJSON.LABEL)) {
         throw new IllegalArgumentException(
               "the room " + file + " has machine " + String.valueOf(index + 1) + " without a run or a label: a machine has both, as strings");
      }
      if (!machine.has(RoomJSON.HOST_ADDRESS)) {
         return new PlannedMachine(machine.text(RoomJSON.RUN), machine.text(RoomJSON.LABEL));
      }
      return new PlannedMachine(machine.text(RoomJSON.RUN), machine.text(RoomJSON.LABEL), RoomJSON.hostAddress(file, machine, index));
   }

   private static int hostAddress(final String file, final FlatJSONObject machine, int index) {
      if (!machine.hasText(RoomJSON.HOST_ADDRESS) || !HostAddress.isHostAddress(machine.text(RoomJSON.HOST_ADDRESS))) {
         throw new IllegalArgumentException("the room " + file + " says machine " + String.valueOf(index + 1) + "'s " + RoomJSON.HOST_ADDRESS + " "
               + HostAddress.complaintAbout(machine.said(RoomJSON.HOST_ADDRESS)));
      }
      return HostAddress.of(machine.text(RoomJSON.HOST_ADDRESS));
   }

   public static RoomPlan read(final String file, final String json) {
      final FlatJSONObject room = RoomJSON.objectOf(file, json);
      return new RoomPlan(file, room.textOr("name", JSONFileName.nameOf(file)), room.textOr("description", RoomJSON.NONE),
            room.textOr("screenshot", RoomJSON.NONE), RoomJSON.machines(file, room), BackgroundJSON.read("the room " + file, room));
   }

   public void dispose() {
   }

}
