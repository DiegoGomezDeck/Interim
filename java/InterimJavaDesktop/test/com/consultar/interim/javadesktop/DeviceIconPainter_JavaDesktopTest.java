package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import org.junit.jupiter.params.*;
import org.junit.jupiter.params.provider.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.host.room.*;

class DeviceIconPainter_JavaDesktopTest {

   private static Painting paintingOf(final DeviceKind kind) {
      return Painting.onWhite(56, 56, graphics -> new DeviceIconPainter_JavaDesktop().paint(graphics, kind, new PageRect(10, 10, 36, 36)));
   }

   @ParameterizedTest
   @EnumSource(DeviceKind.class)
   void theIconOfEachDeviceIsDrawnInItsPlaceAndLeavesItsMargin(final DeviceKind kind) {
      final Painting painting = paintingOf(kind);
      assertTrue(painting.darkestIn(15, 15, 26, 26) < 60);
      assertEquals(255, painting.darkestIn(0, 0, 56, 14));
      assertEquals(255, painting.darkestIn(0, 0, 14, 56));
      assertEquals(255, painting.darkestIn(42, 0, 14, 56));
      assertEquals(255, painting.darkestIn(0, 42, 56, 14));
   }

   @Test
   void theLinesOfAnIconAreNotFilled() {
      assertEquals(Painting.WHITE, paintingOf(DeviceKind.DOVER).colorAt(36, 34));
   }

}
