package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.awt.*;
import java.util.*;
import java.util.List;
import javax.swing.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.display.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.screen.*;
import com.consultar.interim.shared.*;

class ScreenSigns_JavaDesktopTest {

   private static final int       ONLY          = 0;
   private static final int       SECOND        = 1;
   private static final int       SCREEN_MIDDLE = 8 + (606 / 2);
   private static final int       SCREEN_CENTRE = 57 + (808 / 2);
   private static final String    RESUME        = "Resume";
   private static final Dimension ONE_AT_1X     = new Dimension(622, 884);
   private static final Dimension TWO_AT_1X     = new Dimension(1352, 824);

   private final RoomCommandsSpy          commands = new RoomCommandsSpy();
   private final RoomControls_JavaDesktop controls = new RoomControls_JavaDesktop(new Room(XmsmallResources.committedRun("xmsmall")), commands, new SnapshotCommandsSpy(), new DocumentViewerFake());

   private static RoomPanel_JavaDesktop panelOf(final int altos, final Dimension size) {
      final List<AltoScreen> screens = new ArrayList<>();
      for (int machine = 0; machine < altos; machine++) {
         screens.add(new FrameBufferScreen(new FrameBuffer()));
      }
      final RoomPanel_JavaDesktop panel = new RoomPanel_JavaDesktop(new RoomStage(new MachineFocusSpy(), altos, new PageSize(606, 808)), screens, List.of("101", "102").subList(0, altos), new BackgroundPainter_JavaDesktop(Background.none(), "."));
      panel.setSize(size);
      return panel;
   }

   private ScreenSigns_JavaDesktop signsOn(final RoomPanel_JavaDesktop panel, final int altos) {
      final ScreenSigns_JavaDesktop signs = new ScreenSigns_JavaDesktop(controls, altos);
      signs.placeOn(panel);
      panel.doLayout();
      return signs;
   }

   private static Point centreOf(final Component component) {
      final Rectangle bounds = component.getBounds();
      return new Point((int) bounds.getCenterX(), (int) bounds.getCenterY());
   }

   private static Point centreOf(final PageRect frame) {
      return new Point((int) frame.midX(), (int) frame.midY());
   }

   private static List<String> wordsOf(final Container sign) {
      final List<String> words = new ArrayList<>();
      for (final Component part : sign.getComponents()) {
         if (part instanceof final JLabel label) {
            words.add(label.getText());
         }
         if (part instanceof final AbstractButton button) {
            words.add(button.getText());
         }
      }
      return words;
   }

   @Test
   void aRunningAltoThatIsOnShowsNoSign() {
      final ScreenSigns_JavaDesktop signs = signsOn(panelOf(1, ONE_AT_1X), 1);
      assertFalse(signs.pausedSign().isVisible());
      assertFalse(signs.powerOnButton(ONLY).isVisible());
   }

   @Test
   void pausedTheScreenShowsPausedAndAResumeButtonInItsMiddle() {
      final RoomPanel_JavaDesktop   panel = panelOf(1, ONE_AT_1X);
      final ScreenSigns_JavaDesktop signs = signsOn(panel, 1);
      signs.showPaused(true);
      panel.doLayout();
      assertTrue(signs.pausedSign().isVisible());
      assertEquals(List.of("Paused", RESUME), wordsOf(signs.pausedSign()));
      assertEquals(new Point(SCREEN_MIDDLE, SCREEN_CENTRE), centreOf(signs.pausedSign()));
      signs.showPaused(false);
      assertFalse(signs.pausedSign().isVisible());
   }

   @Test
   void inTheOverviewThePausedSignIsInTheMiddleOfTheRoom() {
      final RoomPanel_JavaDesktop   panel = panelOf(2, TWO_AT_1X);
      final ScreenSigns_JavaDesktop signs = signsOn(panel, 2);
      signs.showPaused(true);
      panel.doLayout();
      assertEquals(new Point(TWO_AT_1X.width / 2, TWO_AT_1X.height / 2), centreOf(signs.pausedSign()));
   }

   @Test
   void theResumeButtonAsksTheControlsToResume() {
      final ScreenSigns_JavaDesktop signs = signsOn(panelOf(1, ONE_AT_1X), 1);
      signs.showPaused(true);
      for (final Component part : signs.pausedSign().getComponents()) {
         if (part instanceof final AbstractButton button) {
            button.doClick();
         }
      }
      assertEquals(List.of("pause"), commands.commands);
   }

   @Test
   void anAltoThatIsOffShowsAPowerOnButtonOfTheSharedLayoutInTheMiddleOfItsScreen() {
      final RoomPanel_JavaDesktop   panel = panelOf(1, ONE_AT_1X);
      final ScreenSigns_JavaDesktop signs = signsOn(panel, 1);
      signs.showPower(ONLY, false);
      panel.doLayout();
      assertTrue(signs.powerOnButton(ONLY).isVisible());
      assertEquals("Power on", signs.powerOnButton(ONLY).getText());
      assertEquals(new Rectangle(SCREEN_MIDDLE - 60, SCREEN_CENTRE - 22, 120, 44), signs.powerOnButton(ONLY).getBounds());
      signs.powerOnButton(ONLY).doClick();
      assertEquals(List.of("power on 0"), commands.commands);
      signs.showPower(ONLY, true);
      panel.doLayout();
      assertFalse(signs.powerOnButton(ONLY).isVisible());
   }

   @Test
   void eachAltoOfTheRoomHasItsOwnPowerOnButtonOverItsScreen() {
      final RoomPanel_JavaDesktop   panel = panelOf(2, TWO_AT_1X);
      final ScreenSigns_JavaDesktop signs = signsOn(panel, 2);
      signs.showPower(SECOND, false);
      panel.doLayout();
      assertFalse(signs.powerOnButton(ONLY).isVisible());
      assertTrue(signs.powerOnButton(SECOND).isVisible());
      assertEquals(centreOf(panel.screenFrameOf(SECOND)), centreOf(signs.powerOnButton(SECOND)));
      signs.powerOnButton(SECOND).doClick();
      assertEquals(List.of("power on 1"), commands.commands);
   }

   @Test
   void pausedTheSignOfAnAltoThatIsOffGoesUnderItsPowerOnButtonInsteadOfCoveringIt() {
      final RoomPanel_JavaDesktop   panel = panelOf(1, ONE_AT_1X);
      final ScreenSigns_JavaDesktop signs = signsOn(panel, 1);
      signs.showPower(ONLY, false);
      signs.showPaused(true);
      panel.doLayout();
      final Rectangle button = signs.powerOnButton(ONLY).getBounds();
      final Rectangle sign   = signs.pausedSign().getBounds();
      assertFalse(sign.intersects(button));
      assertTrue(sign.y >= button.y + button.height);
      assertTrue(RoomPanel_JavaDesktop.rectangleOf(panel.screenFrameOf(ONLY)).contains(sign));
      assertEquals(SCREEN_MIDDLE, (int) sign.getCenterX());
   }

   @Test
   void inTheOverviewThePausedSignAlsoLeavesFreeThePowerOnButtonInTheMiddleOfTheRoom() {
      final RoomPanel_JavaDesktop   panel = panelOf(2, TWO_AT_1X);
      final ScreenSigns_JavaDesktop signs = signsOn(panel, 2);
      signs.showPower(ONLY, false);
      signs.showPower(SECOND, false);
      signs.showPaused(true);
      panel.doLayout();
      for (final int machine : List.of(ONLY, SECOND)) {
         assertFalse(signs.pausedSign().getBounds().intersects(signs.powerOnButton(machine).getBounds()));
      }
   }

}
