package com.consultar.interim.javadesktop;

import java.io.*;
import java.nio.file.*;
import java.util.*;
import com.consultar.interim.platform.files.*;
import com.consultar.interim.platform.hashing.*;
import com.consultar.interim.platform.running.*;
import com.consultar.interim.platform.snapshots.*;

class ReferenceSnapshot {

   static final String CONTENT = "hardware 518 b8c84778\nstate 892082 bc8a038f\ndrive 0 2601648 c6df0ee9\nPROMs 9620 6c9b809d\n";

   private static final int SAVED_CYCLES = 150000;
   private static final int LATER_CYCLES = 120000;
   private static final int PACK_BYTES   = 203 * 24 * 534;
   private static final int PATTERN_STEP = 99991;

   private ReferenceSnapshot() {
   }

   static RoomFile file() {
      return new RoomFile("rooms/reference.json", "{\"name\": \"Reference\", \"machines\": [{\"label\": \"Alto\", \"hostAddress\": \"123\", \"controlRAM\": \"1K\", \"drive0\": \"reference.dsk\"}]}");
   }

   private static void savePackIn(final Path folder) throws IOException {
      final byte[] image = new byte[PACK_BYTES];
      for (int index = 0; index < image.length; index += PATTERN_STEP) {
         image[index] = (byte) index;
      }
      Files.write(folder.resolve("reference.dsk"), image);
   }

   private static RoomSnapshot snapshotOf(final RunSession session) {
      return new RoomSnapshot(List.of(session.snapshot()));
   }

   static RoomSnapshot savedIn(final Path folder) throws IOException {
      savePackIn(folder);
      final RunSession session = new RunSession(file().room().machine(0).run(), new RunningPROMsFake(), folder.toString(), new ClockedSessionHost());
      session.session().machine().run(SAVED_CYCLES);
      return snapshotOf(session).withRoomFile(file());
   }

   static RoomSnapshot savedByNative() {
      return RoomSnapshot.from(Bytes.listOf(HexFormat.of().parseHex(ReferenceSnapshotBytes.HEX)));
   }

   static String contentOf(final RoomSnapshot snapshot) {
      final NamedBlocks   blocks  = new NamedBlocks(snapshot.machinesFor(file().room()).get(0).bytes());
      final StringBuilder content = new StringBuilder();
      for (final String name : List.of("hardware", "state", "drive 0", "PROMs")) {
         final List<Byte> bytes    = Inflater.inflated(blocks.at(name));
         final CRC32      checksum = new CRC32();
         checksum.add(bytes);
         content.append(name).append(' ').append(bytes.size()).append(' ').append(Integer.toHexString(checksum.value())).append('\n');
      }
      return content.toString();
   }

   static String goneOnFrom(final RoomSnapshot snapshot) {
      final MachineSnapshot saved   = snapshot.machinesFor(file().room()).get(0);
      final RunSession      session = new RunSession(file().room().machine(0).run(), new RunningPROMsFake(), saved, new ClockedSessionHost());
      session.session().machine().run(LATER_CYCLES);
      return contentOf(snapshotOf(session));
   }

}
