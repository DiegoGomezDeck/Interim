package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class RoomJSON {

   private static final String NONE             = "";
   private static final String MACHINES         = "machines";
   private static final String ENTRY            = "entry";
   private static final String LABEL            = "label";
   private static final String HOST_ADDRESS     = "hostAddress";
   private static final String DRIVE_0          = "drive0";
   private static final String LIST_OF_MACHINES = "it is a list of machines, each a label and a run";

   private static FlatJSONObject objectOf(final String file, final String json) {
      try {
         return new FlatJSONObject(json);
      }
      catch (final IllegalArgumentException notJSON) {
         throw new IllegalArgumentException("the room " + file + " is not JSON (" + notJSON.getMessage() + ")");
      }
   }

   private static boolean isARun(final FlatJSONObject room) {
      return room.has(RoomJSON.DRIVE_0) && !room.has(RoomJSON.MACHINES);
   }

   private static List<RoomMachine> machines(final String file, final FlatJSONObject room) {
      if (RoomJSON.hasNoMachine(room)) {
         throw new IllegalArgumentException("the room " + file + " has no " + RoomJSON.MACHINES + ": " + RoomJSON.LIST_OF_MACHINES);
      }
      if (!room.isList(RoomJSON.MACHINES)) {
         throw new IllegalArgumentException(
               "the room " + file + " says " + RoomJSON.MACHINES + " " + room.said(RoomJSON.MACHINES) + ": " + RoomJSON.LIST_OF_MACHINES);
      }
      final Background           background = BackgroundJSON.read("the room " + file, room);
      final List<FlatJSONObject> listed     = room.list(RoomJSON.MACHINES);
      ArrayList<RoomMachine>     machines   = new ArrayList<>();
      for (int index = 0; index < SharedConversions.toInt(listed.size()); index++) {
         machines.add(RoomJSON.machine(file, listed.get(SharedConversions.toIndex(index)), index, background));
      }
      return machines;
   }

   private static boolean hasNoMachine(final FlatJSONObject room) {
      return !room.has(RoomJSON.MACHINES) || (room.isList(RoomJSON.MACHINES) && room.list(RoomJSON.MACHINES).isEmpty());
   }

   private static RoomMachine machine(final String file, final FlatJSONObject machine, int index, final Background background) {
      final String name = RoomJSON.placeOfMachine(file, index);
      if (!machine.hasText(RoomJSON.LABEL)) {
         throw new IllegalArgumentException(name + " has no " + RoomJSON.LABEL + ": it is the text the machine shows");
      }
      return new RoomMachine(machine.text(RoomJSON.LABEL), RunJSON.runOf(name, RoomJSON.runFile(file, index), machine).onBackground(background),
            machine.has(RoomJSON.HOST_ADDRESS));
   }

   private static String placeOfMachine(final String file, int index) {
      return "machine " + String.valueOf(index + 1) + " of the room " + file;
   }

   private static String runFile(final String file, int index) {
      return JSONFileName.fileOf(JSONFileName.nameOf(file) + "-" + String.valueOf(index + 1));
   }

   private static void refuseSharedHostAddresses(final String file, final List<RoomMachine> machines) {
      for (int index = 0; index < SharedConversions.toInt(machines.size()); index++) {
         final RoomMachine machine = machines.get(SharedConversions.toIndex(index));
         for (int earlier = 0; earlier < index; earlier++) {
            if (RoomJSON.shareAHostAddress(machines.get(SharedConversions.toIndex(earlier)), machine)) {
               throw new IllegalArgumentException(RoomJSON.placeOfMachine(file, index) + " says " + RoomJSON.HOST_ADDRESS + " \""
                     + HostAddress.textOf(machine.run().hostAddress()) + "\", which machine " + String.valueOf(earlier + 1)
                     + " has: each Alto on the room's cable has a host address of its own");
            }
         }
      }
   }

   private static boolean shareAHostAddress(final RoomMachine one, final RoomMachine other) {
      return one.isOnTheRoomCable() && other.isOnTheRoomCable() && one.run().hostAddress() == other.run().hostAddress();
   }

   public static Room ofRun(final Run run, final FlatJSONObject json) {
      final String owner = RunJSON.nameOf(run.file());
      return new Room(run).withBackportLabel(BackportJSON.readLabel(owner, json))
            .withEntry(json.textOr(RoomJSON.ENTRY, RoomJSON.NONE))
            .withSnapshots(NamedSnapshotsJSON.read(owner, json))
            .withSetup(SetupJSON.proposedIn(json));
   }

   public static Room read(final String file, final String json) {
      final FlatJSONObject room = RoomJSON.objectOf(file, json);
      if (RoomJSON.isARun(room)) {
         return RoomJSON.ofRun(RunJSON.read(file, json), room);
      }
      final List<RoomMachine> placed = RoomJSON.machines(file, room);
      RoomJSON.refuseSharedHostAddresses(file, placed);
      return new Room(room.textOr("name", JSONFileName.nameOf(file)), room.textOr("description", RoomJSON.NONE), room.textOr("help", RoomJSON.NONE),
            room.textOr("screenshot", RoomJSON.NONE), FlagJSON.read("the room " + file, room, "featured"), TopicsJSON.read("the room " + file, room),
            BackportJSON.readLabel("the room " + file, room), room.textOr(RoomJSON.ENTRY, RoomJSON.NONE), placed,
            NamedSnapshotsJSON.read("the room " + file, room)).withSetup(SetupJSON.proposedIn(room));
   }

   public static String nameOfMachine(final String file, final Room room, int index) {
      return Objects.equals(room.machine(index).run().file(), file) ? RunJSON.nameOf(file) : RoomJSON.placeOfMachine(file, index);
   }

   public void dispose() {
   }

}
