package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.util.*;
import java.util.List;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.shared.*;

class AltoCardPanel_JavaDesktopTest {

   private static final Color  DANGER = new Color(0xFF6666);
   private static final String HELP   = System.getProperty("interim.resources", "../../resources") + "/help";
   private static final String CHAT   = "network-chat";
   private static final int    FIRST  = 0;
   private static final int    SECOND = 1;

   private final List<String> asked = new ArrayList<>();

   private final AltoCardControls_JavaDesktop controls = new AltoCardControls_JavaDesktop() {

      @Override
      public void toggleAlone(final int machine) {
         asked.add("alone " + machine);
      }

      @Override
      public void askForPower(final boolean on, final int machine) {
         asked.add("power " + on + " " + machine);
      }

      @Override
      public void openSheets(final int machine) {
         asked.add("sheets " + machine);
      }

   };

   private final HelpListener_JavaDesktop listener = new HelpListener_JavaDesktop() {

      @Override
      public void type(final int machine, final String typed) {
         asked.add("type " + machine);
      }

      @Override
      public void goToTheTurn(final int turn) {
         asked.add("turn " + turn);
      }

      @Override
      public void browse(final String site) {
      }

   };

   private static Room roomOf(final String name) {
      return RunArgument_JavaDesktop.of(name, HELP.replace("/help", "")).room();
   }

   private AltoCardPanel_JavaDesktop cardOf(final String name, final int machine) {
      final Room room = roomOf(name);
      return new AltoCardPanel_JavaDesktop(room, machine, new TurnGuide(new RunFolderFiles_JavaDesktop(HELP), room, "rooms/" + name + ".json", RoomHelp_JavaDesktop.NO_SNAPSHOT), controls, listener);
   }

   @Test
   void itShowsTheLabelOfItsAltoThatItIsRunningAndItsMachine() {
      final AltoCardPanel_JavaDesktop card = cardOf(CHAT, SECOND);
      assertEquals(roomOf(CHAT).machine(SECOND).label(), card.nameLabel().getText());
      assertEquals(InfoText.running(), card.statusLabel().getText());
      assertEquals("This Alto", card.altoPart().header().getText().substring(2));
   }

   @Test
   void itsStatusFollowsTheSharedAltoStatus() {
      final AltoCardPanel_JavaDesktop card = cardOf(CHAT, FIRST);
      card.showSpeed(AltoTitle_JavaDesktopTest.speedAt(0.5));
      assertTrue(card.statusLabel().getText().contains("0.50×"));
      assertEquals(DANGER, card.statusLabel().getForeground());
      card.showHalt("a breakpoint", 1234);
      assertEquals(InfoText.halted("a breakpoint", 1234), card.statusLabel().getText());
      card.showPower(false);
      assertEquals(InfoText.off(), card.statusLabel().getText());
   }

   @Test
   void itsAloneTileShowsTheAltoAloneOrTheRoomAgainWithTheSharedTexts() {
      final AltoCardPanel_JavaDesktop card = cardOf(CHAT, SECOND);
      assertEquals(AloneText.tileWhen(false), card.aloneTile().getText());
      assertEquals(AloneText.offeredWhen(false), card.aloneTile().getToolTipText());
      card.aloneTile().doClick();
      card.showAlone(true);
      assertEquals(AloneText.tileWhen(true), card.aloneTile().getText());
      assertEquals(List.of("alone 1"), asked);
   }

   @Test
   void itsPowerTileSwitchesTheAltoOffAndThenOnAgain() {
      final AltoCardPanel_JavaDesktop card = cardOf(CHAT, FIRST);
      assertEquals("Power off", card.powerTile().getText());
      card.powerTile().doClick();
      card.showPower(false);
      assertEquals("Power on", card.powerTile().getText());
      card.powerTile().doClick();
      assertEquals(List.of("power false 0", "power true 0"), asked);
   }

   @Test
   void theCardOfAnAltoWithATurnShowsItsStepsAndTheirButtonsType() {
      final AltoCardPanel_JavaDesktop card = cardOf(CHAT, SECOND);
      card.showTheTurn();
      assertTrue(card.turnPart().isVisible());
      assertTrue(card.turnPart().header().getText().endsWith("Turn 1 of 2"));
   }

   @Test
   void anAltoThatDoesNotPrintHasNoPrintTray() {
      assertFalse(cardOf(CHAT, FIRST).sheetsPart().isVisible());
   }

   @Test
   void theTrayOfAnAltoThatPrintsCountsItsSheetsAndOpensTheirPDF() {
      final AltoCardPanel_JavaDesktop card = cardOf("network-print", printerIn(roomOf("network-print")));
      assertTrue(card.sheetsPart().isVisible());
      assertTrue(card.sheetsPart().header().getText().endsWith("No sheets yet"));
      card.showSheets(List.of(BlankSheet.printed()));
      assertTrue(card.sheetsPart().header().getText().endsWith("1 sheet"));
      card.printTray().openButton().doClick();
      assertEquals(List.of("sheets " + printerIn(roomOf("network-print"))), asked);
   }

   private static int printerIn(final Room room) {
      for (int machine = 0; machine < room.size(); machine++) {
         if (room.machine(machine).run().prints()) {
            return machine;
         }
      }
      throw new IllegalStateException("no Alto prints in " + room.name());
   }

}
