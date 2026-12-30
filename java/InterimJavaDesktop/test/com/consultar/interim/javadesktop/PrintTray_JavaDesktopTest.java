package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.util.*;
import java.util.List;
import javax.swing.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.panels.*;

class PrintTray_JavaDesktopTest {

   private static final int WIDTH = 377;

   private final List<String>          opened = new ArrayList<>();
   private final PrintTray_JavaDesktop tray   = new PrintTray_JavaDesktop(false, () -> opened.add("pdf"));

   private static List<PrintedPage> sheets(final int count) {
      final List<PrintedPage> sheets = new ArrayList<>();
      for (int sheet = 0; sheet < count; sheet++) {
         sheets.add(BlankSheet.printed());
      }
      return sheets;
   }

   @Test
   void anEmptyTraySaysSoAndOffersNoPDF() {
      assertEquals("No sheets yet", tray.countText());
      assertFalse(tray.openButton().isEnabled());
      assertEquals((int) PrintTrayLayout.height(), tray.getPreferredSize().height);
   }

   @Test
   void eachSheetPrintedShowsItsThumbnailOnceAndTheCountAsOnIOS() {
      tray.showSheets(sheets(1));
      assertEquals("1 sheet", tray.countText());
      tray.showSheets(sheets(3));
      assertEquals("3 sheets", tray.countText());
      assertEquals(3, tray.thumbnails().size());
      assertTrue(tray.openButton().isEnabled());
   }

   @Test
   void theThumbnailsAndTheButtonArePlacedByTheSharedPrintTrayLayout() {
      tray.showSheets(sheets(2));
      tray.setSize(WIDTH, (int) PrintTrayLayout.height());
      tray.doLayout();
      final PrintTrayLayout layout = new PrintTrayLayout(WIDTH);
      final AbstractButton  second = tray.thumbnails().get(1);
      final double          ratio  = (double) second.getIcon().getIconWidth() / second.getIcon().getIconHeight();
      assertEquals(RoomPanel_JavaDesktop.rectangleOf(layout.sheetFrame(1, ratio)), second.getBounds());
      assertEquals((int) layout.shareFrame(0).minY(), tray.openButton().getY());
   }

   @Test
   void aThumbnailOrTheButtonOpensThePDFOfTheSheets() {
      tray.showSheets(sheets(1));
      tray.thumbnails().get(0).doClick();
      tray.openButton().doClick();
      assertEquals(List.of("pdf", "pdf"), opened);
   }

   @Test
   void aPrinterThatStacksTheLastSheetOnTopShowsItFirst() {
      final PrintTray_JavaDesktop stacked = new PrintTray_JavaDesktop(true, () -> {});
      stacked.showSheets(sheets(1));
      final Component first = stacked.thumbnails().get(0);
      stacked.showSheets(sheets(2));
      assertSame(first, stacked.thumbnails().get(1));
   }

}
