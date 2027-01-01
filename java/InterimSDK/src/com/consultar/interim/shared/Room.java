package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class Room {

   private static final String  NONE               = "";
   private static final int     NO_CABLE_LANE      = -1;
   private static final boolean ON_THE_ROOM_CABLE  = true;
   private static final boolean OFF_THE_ROOM_CABLE = false;

   private final String                   _name;
   private final String                   _description;
   private final String                   _help;
   private final String                   _screenshot;
   private final boolean                  _featured;
   private final ArrayList<String>        _topics;
   private final String                   _backportLabel;
   private final String                   _entry;
   private final ArrayList<RoomMachine>   _machines;
   private final ArrayList<RoomLane>      _lanes;
   private final ArrayList<NamedSnapshot> _snapshots;
   private final SetupValues              _setup;

   private Room(final String name, final String description, final String help, final String screenshot, boolean featured, final List<String> topics,
                final String backportLabel, final String entry, final List<RoomMachine> machines, final List<NamedSnapshot> snapshots,
                final SetupValues setup) {
      _name          = name;
      _description   = description;
      _help          = help;
      _screenshot    = Room.screenshotOf(screenshot, machines);
      _featured      = featured;
      _topics        = new ArrayList<>(topics);
      _backportLabel = backportLabel;
      _entry         = entry;
      _machines      = new ArrayList<>(machines);
      _lanes         = new ArrayList<>(Room.lanesOf(machines));
      _snapshots     = new ArrayList<>(snapshots);
      _setup         = setup;
   }

   private static String screenshotOf(final String screenshot, final List<RoomMachine> machines) {
      if (!screenshot.isEmpty()) {
         return screenshot;
      }
      return machines.get(SharedConversions.toIndex(0)).run().screenshot();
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
            lanes.set(SharedConversions.toIndex(cableLane), lanes.get(SharedConversions.toIndex(cableLane)).with(index));
         }
      }
      return lanes;
   }

   private static boolean includes(final List<String> texts, final String text) {
      for (int index = 0; index < SharedConversions.toInt(texts.size()); index++) {
         if (Objects.equals(texts.get(SharedConversions.toIndex(index)), text)) {
            return true;
         }
      }
      return false;
   }

   public Room(final String name, final String description, final String help, final String screenshot, boolean featured, final List<String> topics,
               final String backportLabel, final String entry, final List<RoomMachine> machines, final List<NamedSnapshot> snapshots) {
      this(name, description, help, screenshot, featured, topics, backportLabel, entry, machines, snapshots, new SetupValues());
   }

   public Room(final Run run) {
      _name          = run.name();
      _description   = run.description();
      _help          = Room.NONE;
      _screenshot    = run.screenshot();
      _featured      = run.featured();
      _topics        = new ArrayList<>(run.topics());
      _backportLabel = Room.NONE;
      _entry         = Room.NONE;
      _machines      = new ArrayList<>(Room.oneMachineOn(run));
      _lanes         = new ArrayList<>(Room.lanesOf(_machines));
      _snapshots     = new ArrayList<>();
      _setup         = new SetupValues();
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

   public final String help() {
      return _help;
   }

   public final String screenshot() {
      return _screenshot;
   }

   public final boolean hasScreenshotIn(final String folder, ResourceFiles files) {
      return !_screenshot.isEmpty() && RestrictedPath.isIn(folder, _screenshot, files);
   }

   public final String screenshotIn(final String folder) {
      return RestrictedPath.in(folder, _screenshot);
   }

   public final boolean featured() {
      return _featured;
   }

   public final List<String> topics() {
      return _topics;
   }

   public final boolean isAbout(final String topic) {
      return Room.includes(_topics, topic);
   }

   public final String backportLabel() {
      return _backportLabel;
   }

   public final Room withBackportLabel(final String backportLabel) {
      return new Room(_name, _description, _help, _screenshot, _featured, _topics, backportLabel, _entry, _machines, _snapshots, _setup);
   }

   public final String entry() {
      return _entry;
   }

   public final Room withEntry(final String entry) {
      return new Room(_name, _description, _help, _screenshot, _featured, _topics, _backportLabel, entry, _machines, _snapshots, _setup);
   }

   public final int size() {
      return SharedConversions.toInt(_machines.size());
   }

   public final boolean hasSound() {
      for (int index = 0; index < size(); index++) {
         if (machine(index).run().hasSound()) {
            return true;
         }
      }
      return false;
   }

   public final RoomMachine machine(int index) {
      return _machines.get(SharedConversions.toIndex(index));
   }

   public final List<RoomLane> lanes() {
      return _lanes;
   }

   public final List<NamedSnapshot> snapshots() {
      return _snapshots;
   }

   public final Room withSnapshots(final List<NamedSnapshot> snapshots) {
      return new Room(_name, _description, _help, _screenshot, _featured, _topics, _backportLabel, _entry, _machines, snapshots, _setup);
   }

   public final SetupValues setup() {
      return _setup;
   }

   public final Room withSetup(final SetupValues setup) {
      return new Room(_name, _description, _help, _screenshot, _featured, _topics, _backportLabel, _entry, _machines, _snapshots, setup);
   }

   public final List<String> missingPacksIn(final String restricted, ResourceFiles files) {
      ArrayList<String> missing = new ArrayList<>();
      for (int index = 0; index < size(); index++) {
         final List<String> packs = machine(index).run().missingPacksIn(restricted, files);
         for (int pack = 0; pack < SharedConversions.toInt(packs.size()); pack++) {
            if (!Room.includes(missing, packs.get(SharedConversions.toIndex(pack)))) {
               missing.add(packs.get(SharedConversions.toIndex(pack)));
            }
         }
      }
      return missing;
   }

   public final List<NamedSnapshot> snapshotsIn(final String restricted, ResourceFiles files) {
      ArrayList<NamedSnapshot> there = new ArrayList<>();
      for (int index = 0; index < SharedConversions.toInt(_snapshots.size()); index++) {
         final NamedSnapshot snapshot = _snapshots.get(SharedConversions.toIndex(index));
         if (RestrictedPath.isIn(restricted, snapshot.file(), files)) {
            there.add(snapshot);
         }
      }
      return there;
   }

   public final boolean isAvailableIn(final String restricted, ResourceFiles files) {
      return missingPacksIn(restricted, files).isEmpty();
   }

   public void dispose() {
   }

}
