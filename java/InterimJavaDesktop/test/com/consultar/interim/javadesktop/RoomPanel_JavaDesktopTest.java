package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.awt.image.*;
import java.util.*;
import java.util.List;
import org.junit.jupiter.api.*;
import com.consultar.interim.display.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.screen.*;
import com.consultar.interim.shared.*;

class RoomPanel_JavaDesktopTest {

   private static final int       BLACK     = 0x000000;
   private static final int       WHITE     = 0xFFFFFF;
   private static final int       GRAY      = 0x808080;
   private static final int       BAR       = 0x3A3F4A;
   private static final int       FOCUSED   = 0x8AB4FF;
   private static final int       GROUND    = 0x121417;
   private static final int       FIRST     = 0;
   private static final int       SECOND    = 1;
   private static final Dimension ONE_AT_1X = new Dimension(622, 884);
   private static final Dimension TWO_AT_1X = new Dimension(1352, 824);
   private static final PageSize  ALTO      = new PageSize(606, 808);

   private final MachineFocusSpy   focus   = new MachineFocusSpy();
   private final List<FrameBuffer> frames  = List.of(new FrameBuffer(), new FrameBuffer());
   private final List<String>      changes = new ArrayList<>();

   private RoomPanel_JavaDesktop panelOf(final int altos, final Dimension size) {
      final List<AltoScreen> screens = new ArrayList<>();
      for (int machine = 0; machine < altos; machine++) {
         screens.add(new FrameBufferScreen(frames.get(machine)));
      }
      final RoomStage             stage = new RoomStage(focus, altos, ALTO);
      final RoomPanel_JavaDesktop panel = new RoomPanel_JavaDesktop(stage, screens, List.of("101", "102").subList(0, altos), new BackgroundPainter_JavaDesktop(Background.none(), "."));
      panel.observeWith(() -> changes.add("stage"));
      panel.openCardsWith(new RoomCards_JavaDesktop() {

         @Override
         public void toggleCard(final int machine) {
            changes.add("card " + machine);
         }

         @Override
         public void toggleThePanel() {
            changes.add("panel");
         }

      });
      panel.setSize(size);
      return panel;
   }

   private static BufferedImage paintingOf(final RoomPanel_JavaDesktop panel) {
      final BufferedImage picture  = new BufferedImage(panel.getWidth(), panel.getHeight(), BufferedImage.TYPE_INT_RGB);
      final Graphics2D    graphics = picture.createGraphics();
      panel.paint(graphics);
      graphics.dispose();
      return picture;
   }

   private static int colorAt(final BufferedImage picture, final double x, final double y) {
      return picture.getRGB((int) x, (int) y) & 0xFFFFFF;
   }

   @Test
   void theRoomOfOneAltoShowsItsScreenAtOnePixelAPointUnderItsTitleBar() {
      final RoomPanel_JavaDesktop panel  = panelOf(1, ONE_AT_1X);
      final PageRect              screen = panel.screenFrameOf(FIRST);
      assertEquals(new PageRect(8, 57, 606, 808), screen);
      frames.get(FIRST).drawWord(0, 0, (short) 077777);
      panel.showFrame(FIRST);
      final BufferedImage picture = paintingOf(panel);
      assertEquals(WHITE, colorAt(picture, screen.minX(), screen.minY()));
      assertEquals(BLACK, colorAt(picture, screen.minX() + 1, screen.minY()));
      assertEquals(BLACK, colorAt(picture, screen.minX() - 1, screen.midY()));
      assertEquals(GRAY, colorAt(picture, 2, screen.midY()));
      assertEquals(FOCUSED, colorAt(picture, screen.maxX() - 4, screen.minY() - 30));
   }

   @Test
   void aScreenShowsItsLastFrameUntilItIsToldOfTheNext() {
      final RoomPanel_JavaDesktop panel  = panelOf(1, ONE_AT_1X);
      final PageRect              screen = panel.screenFrameOf(FIRST);
      frames.get(FIRST).drawWord(0, 0, (short) 0);
      assertEquals(BLACK, colorAt(paintingOf(panel), screen.minX(), screen.minY()));
      panel.showFrame(FIRST);
      assertEquals(WHITE, colorAt(paintingOf(panel), screen.minX(), screen.minY()));
   }

   @Test
   void theOverviewShowsTheScreenOfEveryAltoWithItsTitleBarAndTheFirstFocused() {
      final RoomPanel_JavaDesktop panel   = panelOf(2, TWO_AT_1X);
      final BufferedImage         picture = paintingOf(panel);
      for (final int machine : List.of(FIRST, SECOND)) {
         final PageRect title = panel.titleFrameOf(machine);
         assertEquals(BLACK, colorAt(picture, panel.screenFrameOf(machine).midX(), panel.screenFrameOf(machine).midY()));
         assertEquals(machine == FIRST ? FOCUSED : BAR, colorAt(picture, title.minX() + 2, title.minY() + 2));
      }
   }

   @Test
   void aClickOnAnAltoFocusesItAndTellsTheWindowOnce() {
      final RoomPanel_JavaDesktop panel  = panelOf(2, TWO_AT_1X);
      final PageRect              second = panel.screenFrameOf(SECOND);
      assertFalse(panel.isOnTheFocusedScreen((int) second.midX(), (int) second.midY()));
      panel.tap((int) second.midX(), (int) second.midY());
      assertEquals(List.of("focus 1"), focus.calls);
      assertEquals(List.of("stage"), changes);
      final PageRect focused = panel.screenFrameOf(SECOND);
      assertTrue(panel.isOnTheFocusedScreen((int) focused.midX(), (int) focused.midY()));
      final PageRect title = panel.titleFrameOf(SECOND);
      assertEquals(FOCUSED, colorAt(paintingOf(panel), title.minX() + 2, title.minY() + 2));
   }

   @Test
   void aClickOnTheFloorChangesNothing() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      panel.tap(2, 2);
      assertEquals(List.of(), focus.calls);
      assertEquals(List.of(), changes);
   }

   @Test
   void theOverviewKeepsTheFocus() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      panel.tap((int) panel.screenFrameOf(SECOND).midX(), (int) panel.screenFrameOf(SECOND).midY());
      panel.showOverview();
      assertEquals(List.of("focus 1"), focus.calls);
      assertEquals(List.of("stage", "stage"), changes);
      assertTrue(panel.isFocused(SECOND));
   }

   @Test
   void withoutTitleBarsTheScreenViewShowsNone() {
      final RoomPanel_JavaDesktop panel = panelOf(1, ONE_AT_1X);
      panel.showTitleBars(false);
      final PageRect screen = panel.screenFrameOf(FIRST);
      assertNotEquals(FOCUSED, colorAt(paintingOf(panel), screen.maxX() - 4, screen.minY() - 30));
      assertEquals(List.of("stage"), changes);
   }

   @Test
   void theDrawnAltosHaveTheirNamesOnStickersOverTheirMonitorsAndNoTitleBars() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      panel.choosePortrait(AltoPortrait.WITH_KEYBOARD);
      final BufferedImage picture = paintingOf(panel);
      final PageRect      monitor = panel.monitorFrameOf(FIRST);
      final PageRect      sticker = new NameSticker(monitor).label();
      assertEquals(0xFBF9F2, colorAt(picture, sticker.midX() - 12, sticker.minY() + 4));
      assertEquals(BLACK, colorAt(picture, panel.screenFrameOf(FIRST).midX(), panel.screenFrameOf(FIRST).midY()));
   }

   @Test
   void theFocusedAltoIsShownAloneLargerThanInTheRoomAndThenTheRoomAgain() {
      final RoomPanel_JavaDesktop panel = panelOf(2, new Dimension(2000, 1300));
      panel.tap((int) panel.screenFrameOf(SECOND).midX(), (int) panel.screenFrameOf(SECOND).midY());
      final PageRect inTheRoom = panel.screenFrameOf(SECOND);
      panel.toggleAlone();
      assertTrue(panel.isAlone());
      assertFalse(panel.shows(FIRST));
      assertTrue(panel.screenFrameOf(SECOND).width() > inTheRoom.width());
      panel.toggleAlone();
      assertFalse(panel.isAlone());
      assertEquals(inTheRoom, panel.screenFrameOf(SECOND));
      assertEquals(List.of("stage", "stage", "stage"), changes);
   }

   @Test
   void theOverviewShowsAloneTheAltoWithTheFocus() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      panel.toggleAlone();
      assertTrue(panel.isAlone());
      assertTrue(panel.shows(FIRST));
      assertFalse(panel.shows(SECOND));
   }

   @Test
   void theAltoOfARoomOfOneIsShownAloneToo() {
      final RoomPanel_JavaDesktop panel = panelOf(1, ONE_AT_1X);
      panel.toggleAlone();
      assertTrue(panel.isAlone());
      assertTrue(panel.shows(FIRST));
   }

   @Test
   void spreadingTheOverviewOverAnAltoFocusesItAndPinchingShowsTheOverviewAgainWithTheSameFocus() {
      final RoomPanel_JavaDesktop panel  = panelOf(2, TWO_AT_1X);
      final PageRect              second = panel.screenFrameOf(SECOND);
      panel.turn(PinchTurn.APART, (int) second.midX(), (int) second.midY());
      assertTrue(panel.isFocused(SECOND));
      assertEquals(RoomStop.WHOLE_PIXELS, panel.stage().stop());
      panel.turn(PinchTurn.TOGETHER, 0, 0);
      assertEquals(RoomStop.OVERVIEW, panel.stage().stop());
      assertTrue(panel.isFocused(SECOND));
      assertEquals(List.of("focus 1"), focus.calls);
      assertEquals(List.of("stage", "stage"), changes);
   }

   @Test
   void pinchingTheOverviewLeavesItAsItIs() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      panel.turn(PinchTurn.TOGETHER, 0, 0);
      assertEquals(List.of(), changes);
   }

   @Test
   void theTitleBarShowsTheSpeedOfItsAltoUntilTheAltoIsSwitchedOff() {
      final RoomPanel_JavaDesktop panel = panelOf(1, ONE_AT_1X);
      final PageRect              title = panel.titleFrameOf(FIRST);
      panel.showSpeed(FIRST, AltoTitle_JavaDesktopTest.speedAt(1));
      assertEquals(GROUND, colorAt(paintingOf(panel), title.minX() + 503, title.midY()));
      panel.showPower(FIRST, false);
      assertEquals(FOCUSED, colorAt(paintingOf(panel), title.minX() + 503, title.midY()));
   }

   private static void tapOn(final RoomPanel_JavaDesktop panel, final PageRect place) {
      panel.tap((int) place.midX(), (int) place.midY());
   }

   @Test
   void theButtonAtTheEndOfTheTitleBarShowsTheAltoAloneAndThenTheRoomAgain() {
      final RoomPanel_JavaDesktop panel = panelOf(1, ONE_AT_1X);
      final PageRect              title = panel.titleFrameOf(FIRST);
      assertEquals(new PageRect(title.maxX() - 44, title.minY(), 44, title.height()), panel.aloneButtonOf(FIRST));
      tapOn(panel, panel.aloneButtonOf(FIRST));
      assertTrue(panel.isAlone());
      tapOn(panel, panel.aloneButtonOf(FIRST));
      assertFalse(panel.isAlone());
      assertEquals(List.of("stage", "stage"), changes);
   }

   @Test
   void inTheOverviewTheAloneButtonOfATurnedTitleIsAtItsTopAndFocusesItsAlto() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      final PageRect              title = panel.titleFrameOf(SECOND);
      assertTrue(title.height() > title.width());
      assertEquals(new PageRect(title.minX(), title.minY(), title.width(), 44), panel.aloneButtonOf(SECOND));
      tapOn(panel, panel.aloneButtonOf(SECOND));
      assertTrue(panel.isAlone());
      assertTrue(panel.isFocused(SECOND));
   }

   @Test
   void aClickOnTheRestOfATitleBarOpensTheCardOfItsAltoAsItsNameButtonOnTheWeb() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      final PageRect              title = panel.titleFrameOf(FIRST);
      panel.tap((int) title.midX(), (int) title.maxY() - 60);
      assertEquals(List.of("card 0"), changes);
      assertEquals(List.of(), focus.calls);
   }

   @Test
   void hiddenTitleBarsTakeNoClicks() {
      final RoomPanel_JavaDesktop panel = panelOf(1, ONE_AT_1X);
      final PageRect              alone = panel.aloneButtonOf(FIRST);
      panel.showTitleBars(false);
      changes.clear();
      tapOn(panel, alone);
      assertFalse(panel.isAlone());
      assertEquals(List.of(), changes);
   }

   @Test
   void theRoundPanelButtonIsPaintedInTheCornerThatTheStageKeepsFreeForIt() {
      final RoomPanel_JavaDesktop panel  = panelOf(1, ONE_AT_1X);
      final PageRect              before = panel.screenFrameOf(FIRST);
      panel.showPanelButton(true);
      final PageRect button = panel.stage().panelButton();
      assertFalse(panel.screenFrameOf(FIRST).meets(button));
      assertNotEquals(before, panel.screenFrameOf(FIRST));
      final BufferedImage picture = paintingOf(panel);
      assertEquals(WHITE, colorAt(picture, button.midX() - 9, button.midY()));
      assertNotEquals(GRAY, colorAt(picture, button.midX() - 4, button.midY() - 4));
      assertEquals(List.of("stage"), changes);
   }

   @Test
   void aClickOnThePanelButtonOpensOrClosesThePanel() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      panel.showPanelButton(true);
      changes.clear();
      tapOn(panel, panel.stage().panelButton());
      assertEquals(List.of("panel"), changes);
   }

   @Test
   void withoutThePanelButtonItsCornerIsOnlyTheRoom() {
      final RoomPanel_JavaDesktop panel  = panelOf(1, ONE_AT_1X);
      final PageRect              button = panel.stage().panelButton();
      tapOn(panel, button);
      assertEquals(List.of(), changes);
      assertEquals(BLACK, colorAt(paintingOf(panel), button.midX() - 4, button.midY() - 4));
   }

   @Test
   void anAltoCanBeFocusedAndShownAloneByItsNumberAsTheCardsAndTheHelpAsk() {
      final RoomPanel_JavaDesktop panel = panelOf(2, TWO_AT_1X);
      panel.focus(SECOND);
      panel.focus(SECOND);
      assertTrue(panel.isFocused(SECOND));
      panel.toggleAloneOf(FIRST);
      assertTrue(panel.isAlone());
      assertTrue(panel.isFocused(FIRST));
      assertEquals(List.of("stage", "stage"), changes);
   }

}
