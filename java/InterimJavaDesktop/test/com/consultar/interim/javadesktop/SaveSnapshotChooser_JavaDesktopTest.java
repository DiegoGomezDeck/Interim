package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.io.*;
import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.platform.snapshots.*;
import com.consultar.interim.shared.*;

class SaveSnapshotChooser_JavaDesktopTest {

   private static final Room ONE_ALTO = new Room(RunJSON.read("one.json", "{\"drive0\": null}"));

   private final SaveSnapshotChooser_JavaDesktop chooser = new SaveSnapshotChooser_JavaDesktop(SnapshotCommandsSpy.PROPOSAL);

   @Test
   void itAsksWhereToSaveASnapshotWithTheProposedNameAsItsFile() {
      assertEquals("Save a snapshot", chooser.chooser().getDialogTitle());
      assertEquals(SnapshotCommandsSpy.PROPOSAL + ".snapshot", chooser.chooser().getSelectedFile().getName());
   }

   @Test
   void itSavesTheDisksAndTheROMsUnlessTheyAreLeftOutAsIOSAndTheWebDo() {
      assertTrue(chooser.disks().isSelected());
      assertTrue(chooser.roms().isSelected());
   }

   @Test
   void theSnapshotHasTheDescriptionAndTheAuthorTypedAndWhatIsChosen() {
      chooser.description().setText("Two stations, after some typing");
      chooser.author().setText("Ada");
      chooser.roms().setSelected(false);
      final SnapshotContents contents = chooser.contents();
      final RoomSnapshot     chosen   = contents.chosenFrom(new RoomSnapshot(List.of()), ONE_ALTO, new OriginalPacks("nowhere"));
      assertEquals("Two stations, after some typing", chosen.notes().description());
      assertEquals("Ada", chosen.notes().author());
   }

   @Test
   void theFileChosenIsASnapshotFileEvenIfItsNameDoesNotSaySo() {
      assertEquals("/saved/two.snapshot", chooser.pathOf(new File("/saved/two")));
      assertEquals("/saved/two.snapshot", chooser.pathOf(new File("/saved/two.snapshot")));
   }

}
