package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.cpu.*;
import com.consultar.interim.platform.running.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;

class RoomSnapshotsTest {

   private static final Room ROOM = RoomJSON.read("two.json", "{\"machines\": [{\"label\": \"Left\", \"drive0\": null, \"hostAddress\": \"101\"}, {\"label\": \"Right\", \"drive0\": null, \"hostAddress\": \"102\"}]}");

   private final PROMImages    proms  = new RunningPROMsFake();
   private final RoomLockSpy   lock   = new RoomLockSpy();
   private final RoomRunnerSpy runner = new RoomRunnerSpy();
   private final RunSession    left   = sessionFrom(new StartFromScratch("restricted"), 0);
   private final RunSession    right  = sessionFrom(new StartFromScratch("restricted"), 1);

   private RunSession sessionFrom(final RoomStart start, final int machine) {
      return start.sessionOf(ROOM, machine, proms, new ClockedSessionHost());
   }

   private RoomSnapshots snapshots() {
      return new RoomSnapshots(ROOM, lock, runner, new RunSessions(List.of(left, right)));
   }

   @Test
   void aRoomIsSavedWithItsLockAndItsCableSilentAndEveryAltoGoesOnFromWhereItWas() {
      left.session().machine().run(1000);
      right.session().machine().run(2000);
      final RoomSnapshot      saved = RoomSnapshot.from(snapshots().take().bytes());
      final StartFromSnapshot start = new StartFromSnapshot(saved);
      assertEquals(1, lock.locks);
      assertFalse(lock.isLocked());
      assertEquals(List.of("await silence"), runner.calls);
      assertFalse(start.isFromScratch());
      assertEquals(left.session().cycles(), sessionFrom(start, 0).session().cycles());
      assertEquals(right.session().cycles(), sessionFrom(start, 1).session().cycles());
   }

   @Test
   void aSnapshotOpensOnlyInARoomWithItsAltos() {
      final Room one = RoomJSON.read("one.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}");
      assertEquals("", snapshots().take().refusalFor(ROOM));
      assertEquals("this snapshot has 2 Altos, and the room has 1 Alto", snapshots().take().refusalFor(one));
   }

}
