package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import javax.swing.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.room.*;

class ViewMenu_JavaDesktopTest {

   private static final int OVERVIEW      = 0;
   private static final int ALONE         = 1;
   private static final int SCREEN        = 3;
   private static final int WITH_KEYBOARD = 4;
   private static final int WHOLE         = 5;
   private static final int TITLE_BARS    = 7;

   private static final class LookSpy implements RoomLook_JavaDesktop {

      final List<String> looks = new ArrayList<>();

      @Override
      public void showOverview() {
         looks.add("overview");
      }

      @Override
      public void choosePortrait(final AltoPortrait portrait) {
         looks.add(portrait.toString());
      }

      @Override
      public void showTitleBars(final boolean shown) {
         looks.add("title bars " + shown);
      }

      @Override
      public void toggleAlone() {
         looks.add("alone");
      }

   }

   private final LookSpy look = new LookSpy();

   private static String textOf(final ViewMenu_JavaDesktop menu, final int item) {
      return menu.menu().getItem(item).getText();
   }

   @Test
   void itOffersTheOverviewTheThreeViewsOfTheAltosAsOnTheWebAndTheTitleBars() {
      final ViewMenu_JavaDesktop menu = new ViewMenu_JavaDesktop(look, 2);
      assertEquals("View", menu.menu().getText());
      assertEquals("Overview", textOf(menu, OVERVIEW));
      assertEquals(List.of("Screen", "With keyboard", "Whole Alto", "Title bars"), List.of(textOf(menu, SCREEN), textOf(menu, WITH_KEYBOARD), textOf(menu, WHOLE), textOf(menu, TITLE_BARS)));
      assertTrue(menu.menu().getItem(SCREEN).isSelected());
      assertTrue(menu.menu().getItem(TITLE_BARS).isSelected());
   }

   @Test
   void theOverviewIsOfferedOnlyWhileAnAltoOfSeveralIsFocused() {
      final ViewMenu_JavaDesktop menu = new ViewMenu_JavaDesktop(look, 2);
      menu.showFocused(false);
      assertFalse(menu.menu().getItem(OVERVIEW).isEnabled());
      menu.showFocused(true);
      assertTrue(menu.menu().getItem(OVERVIEW).isEnabled());
      menu.menu().getItem(OVERVIEW).doClick();
      assertEquals(List.of("overview"), look.looks);
   }

   @Test
   void aRoomOfOneAltoHasNoOverviewButShowsItsAltoAlone() {
      final ViewMenu_JavaDesktop menu = new ViewMenu_JavaDesktop(look, 1);
      assertEquals("Show only this Alto", textOf(menu, 0));
      assertTrue(menu.menu().getItem(0).isEnabled());
      assertEquals("Screen", textOf(menu, 2));
   }

   @Test
   void theShownAltoCanBeShownAloneAndThenTheRoomAgainAsTheWebOffersIt() {
      final ViewMenu_JavaDesktop menu = new ViewMenu_JavaDesktop(look, 2);
      menu.showFocused(false);
      assertFalse(menu.menu().getItem(ALONE).isEnabled());
      menu.showFocused(true);
      assertTrue(menu.menu().getItem(ALONE).isEnabled());
      assertEquals("Show only this Alto", textOf(menu, ALONE));
      menu.menu().getItem(ALONE).doClick();
      menu.showAlone(true);
      assertEquals("Show the room again", textOf(menu, ALONE));
      menu.showAlone(false);
      assertEquals("Show only this Alto", textOf(menu, ALONE));
      assertEquals(List.of("alone"), look.looks);
   }

   @Test
   void choosingAViewDrawsTheAltosSoAndKeepsOnlyItChosen() {
      final ViewMenu_JavaDesktop menu = new ViewMenu_JavaDesktop(look, 2);
      menu.menu().getItem(WHOLE).doClick();
      menu.menu().getItem(WITH_KEYBOARD).doClick();
      assertEquals(List.of("WHOLE", "WITH_KEYBOARD"), look.looks);
      assertTrue(menu.menu().getItem(WITH_KEYBOARD).isSelected());
      assertFalse(menu.menu().getItem(WHOLE).isSelected());
   }

   @Test
   void theTitleBarsCanBeHidden() {
      final ViewMenu_JavaDesktop menu = new ViewMenu_JavaDesktop(look, 2);
      final JMenuItem            bars = menu.menu().getItem(TITLE_BARS);
      bars.doClick();
      bars.doClick();
      assertEquals(List.of("title bars false", "title bars true"), look.looks);
   }

}
