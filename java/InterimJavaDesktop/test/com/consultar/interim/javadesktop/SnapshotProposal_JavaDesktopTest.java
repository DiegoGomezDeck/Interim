package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.time.*;
import org.junit.jupiter.api.*;

class SnapshotProposal_JavaDesktopTest {

   private static final LocalDateTime MORNING = LocalDateTime.of(2026, 12, 3, 9, 5, 42);

   @Test
   void theProposedNameIsTheNameOfTheDemoAndTheMinuteAsTheOtherPortsProposeIt() {
      assertEquals("network-mail-2026-12-03 09.05", SnapshotProposal_JavaDesktop.of("rooms/network-mail.json", MORNING));
      assertEquals("xmsmall-2026-12-03 09.05", SnapshotProposal_JavaDesktop.of("xmsmall.json", MORNING));
      assertEquals("games-2026-12-03 09.05", SnapshotProposal_JavaDesktop.of("runs/games.dsk", MORNING));
   }

}
