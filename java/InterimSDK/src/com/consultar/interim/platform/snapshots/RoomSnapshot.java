package com.consultar.interim.platform.snapshots;

import com.consultar.interim.display.FrameBuffer;
import com.consultar.interim.host.help.SnapshotNotes;
import com.consultar.interim.platform.files.Bytes;
import com.consultar.interim.platform.files.InstalledPROMs;
import com.consultar.interim.platform.hashing.CRC32;
import com.consultar.interim.shared.HostAddress;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.words.Conversions;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Objects;
import java.util.TreeMap;

public class RoomSnapshot {

   private final ArrayList<MachineSnapshot> _machines;
   private final RoomFile                   _roomFile;
   private final SnapshotNotes              _notes;

   private static String nameOf(int machine) {
      return "Alto " + String.valueOf(machine + 1);
   }

   private static String countOf(int machines) {
      return machines == 1 ? "1 Alto" : String.valueOf(machines) + " Altos";
   }

   private static RoomFile roomFileIn(final NamedBlocks blocks) {
      if (!blocks.has(GlobalMembersRoomSnapshot.ROOM_DEMO) || !blocks.has(GlobalMembersRoomSnapshot.ROOM_JSON)) {
         return null;
      }
      return RoomFile.at(Bytes.textOf(blocks.at(GlobalMembersRoomSnapshot.ROOM_DEMO)), Bytes.textOf(blocks.at(GlobalMembersRoomSnapshot.ROOM_JSON)));
   }

   private static SnapshotNotes notesIn(final NamedBlocks blocks) {
      return new SnapshotNotes(RoomSnapshot.textIn(blocks, GlobalMembersRoomSnapshot.DESCRIPTION),
            RoomSnapshot.textIn(blocks, GlobalMembersRoomSnapshot.AUTHOR));
   }

   private static String textIn(final NamedBlocks blocks, final String name) {
      return blocks.has(name) ? Bytes.textOf(blocks.at(name)) : "";
   }

   private static List<MachineSnapshot> machinesIn(final NamedBlocks blocks) {
      ArrayList<MachineSnapshot> machines = new ArrayList<>();
      while (blocks.has(RoomSnapshot.nameOf(machines.size()))) {
         machines.add(new MachineSnapshot(blocks.at(RoomSnapshot.nameOf(machines.size()))));
      }
      return machines;
   }

   private static List<Byte> checksumOf(final List<Byte> bytes) {
      CRC32           checksum = new CRC32();
      ArrayList<Byte> written  = new ArrayList<>();
      checksum.add(bytes);
      for (int shift = (SharedConversions.toInt(GlobalMembersRoomSnapshot.CHECKSUM_BYTES) - 1)
            * GlobalMembersRoomSnapshot.BYTE_BITS; shift >= 0; shift -= GlobalMembersRoomSnapshot.BYTE_BITS) {
         written.add(SharedConversions.toByte(Conversions.toInt(checksum.value() >>> shift)));
      }
      return written;
   }

   private static List<Byte> blocksIn(final List<Byte> bytes) {
      final List<Byte> signature = Bytes.ofText(GlobalMembersRoomSnapshot.SIGNATURE);
      if (bytes.size() < signature.size() || !Bytes.part(bytes, 0, signature.size()).equals(signature)) {
         throw new IllegalStateException("this is not a snapshot of Interim");
      }
      final int first = signature.size() + GlobalMembersRoomSnapshot.CHECKSUM_BYTES;
      if (bytes.size() < first || !RoomSnapshot.checksumOf(Bytes.part(bytes, first, bytes.size() - first))
            .equals(Bytes.part(bytes, signature.size(), GlobalMembersRoomSnapshot.CHECKSUM_BYTES))) {
         throw new IllegalStateException("the snapshot is damaged");
      }
      return Bytes.part(bytes, first, bytes.size() - first);
   }

   private RoomSnapshot(final NamedBlocks blocks) {
      _machines = new ArrayList<>(RoomSnapshot.machinesIn(blocks));
      _roomFile = RoomSnapshot.roomFileIn(blocks);
      _notes    = RoomSnapshot.notesIn(blocks);
   }

   private RoomSnapshot(final List<MachineSnapshot> machines, final RoomFile roomFile, final SnapshotNotes notes) {
      _machines = new ArrayList<>(machines);
      _roomFile = roomFile;
      _notes    = notes;
   }

   private boolean opensInItsOwnRoom() {
      return _roomFile != null && _roomFile.isReadable();
   }

   private Room atTheSavedAddress(final Room room) {
      final Run run = room.machine(0).run();
      if (!run.isOnUDPCable() || room.size() != 1 || _machines.size() != 1) {
         return room;
      }
      return new Room(run.onHostAddress(HostAddress.of(_machines.get(0).hardware().hostAddress()))).withSnapshots(room.snapshots())
            .withSetup(room.setup());
   }

   private boolean isOnlyOneOnItsAddress(int machine) {
      int onTheAddress = 0;
      for (final MachineSnapshot other : _machines) {
         if (Objects.equals(other.hardware().hostAddress(), _machines.get(machine).hardware().hostAddress())) {
            onTheAddress++;
         }
      }
      return onTheAddress == 1;
   }

   private String machineToldApart(int machine) {
      return isOnlyOneOnItsAddress(machine) ? "the Alto " + _machines.get(machine).hardware().hostAddress()
            : "the Alto number " + String.valueOf(machine + 1);
   }

   public RoomSnapshot(final RoomSnapshot that) {
      _machines = new ArrayList<>(that._machines);
      _roomFile = that._roomFile;
      _notes    = that._notes;
   }

   public RoomSnapshot(final List<MachineSnapshot> machines) {
      _machines = new ArrayList<>(machines);
      _roomFile = null;
      _notes    = new SnapshotNotes();
   }

   public RoomSnapshot(final String path) {
      this(new NamedBlocks(RoomSnapshot.blocksIn(SnapshotBytes.readFrom(path))));
   }

   public static RoomSnapshot from(final List<Byte> bytes) {
      return new RoomSnapshot(new NamedBlocks(RoomSnapshot.blocksIn(bytes)));
   }

   public static RoomSnapshot ofLanes(final Room room, final List<RoomSnapshot> lanes) {
      TreeMap<Integer, MachineSnapshot> places = new TreeMap<>();
      for (int lane = 0; lane < lanes.size(); lane++) {
         for (int index = 0; index < room.lanes().get(lane).size(); index++) {
            places.put(room.lanes().get(lane).machine(index), lanes.get(lane)._machines.get(SharedConversions.toIndex(index)));
         }
      }
      ArrayList<MachineSnapshot> machines = new ArrayList<>();
      for (final Map.Entry<Integer, MachineSnapshot> place : places.entrySet()) {
         machines.add(new MachineSnapshot(place.getValue()));
      }
      return new RoomSnapshot(machines);
   }

   public final RoomSnapshot withRoomFile(final RoomFile file) {
      return new RoomSnapshot(_machines, file, _notes);
   }

   public final RoomSnapshot withNotes(final SnapshotNotes notes) {
      return new RoomSnapshot(_machines, _roomFile, notes);
   }

   public final RoomSnapshot withMachines(final List<MachineSnapshot> machines) {
      return new RoomSnapshot(machines, _roomFile, _notes);
   }

   public final RoomSnapshot withoutPROMs() {
      ArrayList<MachineSnapshot> machines = new ArrayList<>();
      for (final MachineSnapshot machine : _machines) {
         MachineSnapshot lighter = new MachineSnapshot(machine);
         lighter.removePROMs();
         machines.add(new MachineSnapshot(lighter));
      }
      return withMachines(machines);
   }

   public final SnapshotNotes notes() {
      return _notes;
   }

   public final RoomFile roomFile() {
      if (_roomFile == null) {
         throw new IllegalStateException("this snapshot does not carry its room: open the room it was saved in and choose it there");
      }
      _roomFile.room();
      return _roomFile;
   }

   public final RoomFile roomFileOr(final RoomFile today) {
      return opensInItsOwnRoom() ? _roomFile : today;
   }

   public final Room roomOr(final Room today) {
      return opensInItsOwnRoom() ? atTheSavedAddress(_roomFile.room()) : today;
   }

   public final List<Byte> bytes() {
      NamedBlocks blocks = new NamedBlocks();
      for (int machine = 0; machine < _machines.size(); machine++) {
         blocks.add(RoomSnapshot.nameOf(machine), _machines.get(machine).bytes());
      }
      if (_roomFile != null) {
         blocks.add(GlobalMembersRoomSnapshot.ROOM_DEMO, Bytes.ofText(_roomFile.demo()));
         blocks.add(GlobalMembersRoomSnapshot.ROOM_JSON, Bytes.ofText(_roomFile.json()));
      }
      if (!_notes.description().isEmpty()) {
         blocks.add(GlobalMembersRoomSnapshot.DESCRIPTION, Bytes.ofText(_notes.description()));
      }
      if (!_notes.author().isEmpty()) {
         blocks.add(GlobalMembersRoomSnapshot.AUTHOR, Bytes.ofText(_notes.author()));
      }
      final List<Byte> written  = blocks.bytes();
      final List<Byte> checksum = RoomSnapshot.checksumOf(written);
      List<Byte>       bytes    = Bytes.ofText(GlobalMembersRoomSnapshot.SIGNATURE);
      bytes.addAll(checksum);
      bytes.addAll(written);
      return bytes;
   }

   public final void writeTo(final String path) {
      SnapshotBytes.writeTo(path, bytes());
   }

   public final int size() {
      return SharedConversions.toInt(_machines.size());
   }

   public final void restoreScreen(int machine, FrameBuffer screen) {
      _machines.get(SharedConversions.toIndex(machine)).restoreScreen(screen);
   }

   public final boolean hasPROMs() {
      for (final MachineSnapshot machine : _machines) {
         if (!machine.hasPROMs()) {
            return false;
         }
      }
      return true;
   }

   public final void requirePROMs(final Room today, final InstalledPROMs installed) {
      final Room                  room     = roomOr(today);
      final List<MachineSnapshot> machines = machinesFor(room);
      for (int machine = 0; machine < room.size(); machine++) {
         machines.get(SharedConversions.toIndex(machine)).promsOr(installed.of(room.machine(machine).run()));
      }
   }

   public final String refusalFor(final Room room) {
      if (size() != room.size()) {
         return "this snapshot has " + RoomSnapshot.countOf(size()) + ", and the room has " + RoomSnapshot.countOf(room.size());
      }
      for (int machine = 0; machine < _machines.size(); machine++) {
         final String difference = _machines.get(machine)
               .hardware()
               .differenceFrom(new MachineHardware(room.machine(SharedConversions.toInt(machine)).run()));
         if (!difference.isEmpty()) {
            return machineToldApart(machine) + " of this snapshot " + difference;
         }
      }
      return "";
   }

   public final List<MachineSnapshot> machinesFor(final Room room) {
      final String refusal = refusalFor(room);
      if (!refusal.isEmpty()) {
         throw new IllegalStateException(refusal);
      }
      return _machines;
   }

   public void dispose() {
   }

}
