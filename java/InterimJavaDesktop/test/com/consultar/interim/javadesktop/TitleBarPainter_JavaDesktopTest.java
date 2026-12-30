package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.panels.*;

class TitleBarPainter_JavaDesktopTest {

   private static final int      BAR     = 0x3A3F4A;
   private static final int      FOCUSED = 0x8AB4FF;
   private static final int      DANGER  = 0xFF6666;
   private static final int      GROUND  = 0x121417;
   private static final int      LAST    = 511;
   private static final PageRect NARROW  = new PageRect(20, 10, 210, 38);
   private static final PageRect OF_SIX  = new PageRect(20, 10, 261, 38);
   private static final PageRect ABOVE   = new PageRect(20, 10, 606, 38);
   private static final PageRect BESIDE  = new PageRect(10, 20, 38, 606);

   private static Painting paintingOf(final AltoTitle_JavaDesktop title, final PageRect bar, final boolean isTurned, final boolean isFocused) {
      return Painting.onWhite(700, 700, graphics -> new TitleBarPainter_JavaDesktop().paint(graphics, title, bar, isTurned, isFocused, false));
   }

   private static Painting paintingOf(final String label, final PageRect bar, final boolean isTurned, final boolean isFocused) {
      return paintingOf(new AltoTitle_JavaDesktop(label), bar, isTurned, isFocused);
   }

   private static AltoTitle_JavaDesktop measuredAt(final double... ratios) {
      final AltoTitle_JavaDesktop title = new AltoTitle_JavaDesktop("101");
      for (final double ratio : ratios) {
         title.showSpeed(AltoTitle_JavaDesktopTest.speedAt(ratio));
      }
      return title;
   }

   @Test
   void aTitleBarIsSlateWithItsLabelInWhiteFromItsStartAsOnTheWeb() {
      final Painting bar = paintingOf("101 Alto II XM: FTP User", ABOVE, false, false);
      assertEquals(BAR, bar.colorAt(22, 12));
      assertEquals(BAR, bar.colorAt(620, 45));
      assertEquals(Painting.WHITE, bar.colorAt(19, 12));
      assertTrue(bar.lightestIn(30, 20, 60, 18) > 0xE0);
      assertEquals(BAR, bar.colorAt(400, 29));
   }

   @Test
   void theTitleBarOfTheFocusedAltoIsInTheAccentWithDarkLetters() {
      final Painting bar = paintingOf("102", ABOVE, false, true);
      assertEquals(FOCUSED, bar.colorAt(22, 12));
      assertTrue(bar.darkestIn(30, 20, 20, 18) < 0x40);
   }

   @Test
   void aTurnedTitleBarReadsUpwardsFromItsBottom() {
      final Painting bar = paintingOf("101 Alto II XM: FTP User", BESIDE, true, false);
      assertEquals(BAR, bar.colorAt(12, 22));
      assertTrue(bar.lightestIn(20, 520, 18, 90) > 0xE0);
      assertEquals(BAR, bar.colorAt(29, 100));
   }

   @Test
   void aLongTitleBarShowsABarForEachMeasuredSecondEndingWithTheLastBesideTheRatioAsTheWeb() {
      final Painting bar = paintingOf(measuredAt(1, 1, 0.5), ABOVE, false, false);
      assertEquals(DANGER, bar.colorAt(20 + LAST + 1, 10 + 25));
      assertEquals(FOCUSED, bar.colorAt(20 + LAST - 2, 10 + 25));
      assertEquals(GROUND, bar.colorAt(20 + LAST - 8, 10 + 25));
      assertTrue(bar.lightestIn(20 + LAST + 10, 14, 36, 20) > 0x40);
   }

   @Test
   void anAltoNotYetMeasuredShowsNoSpeed() {
      final Painting bar = paintingOf("101", ABOVE, false, false);
      assertEquals(BAR, bar.colorAt(20 + LAST + 1, 10 + 25));
   }

   @Test
   void theTitleBarOfAnAltoOfARoomOfSixShowsItsSpeed() {
      final Painting bar = paintingOf(measuredAt(1, 1), OF_SIX, false, false);
      assertEquals(GROUND, bar.colorAt(20 + 261 - 44 - 4, 10 + 19));
      assertTrue(bar.lightestIn(20 + 261 - 44 - 43, 14, 35, 28) > 0x40);
   }

   @Test
   void aShortTitleBarHasNoRoomForTheSpeed() {
      final Painting bar = paintingOf(measuredAt(1, 1), NARROW, false, false);
      assertEquals(BAR, bar.colorAt(20 + 210 - 44 - 20, 10 + 25));
   }

   @Test
   void theButtonThatShowsTheAltoAloneIsAtTheEndOfTheBarInTheColourOfTheLetters() {
      final Painting bar = paintingOf("101", ABOVE, false, false);
      assertTrue(bar.lightestIn(20 + 606 - 44, 10, 44, 38) > 0xE0);
   }

   @Test
   void theEndOfATurnedTitleBarIsAtItsTop() {
      final Painting bar = paintingOf(measuredAt(1, 1), BESIDE, true, false);
      assertEquals(FOCUSED, bar.colorAt(10 + 25, 20 + 606 - LAST - 1));
      assertTrue(bar.lightestIn(10, 20, 38, 44) > 0xE0);
   }

}
