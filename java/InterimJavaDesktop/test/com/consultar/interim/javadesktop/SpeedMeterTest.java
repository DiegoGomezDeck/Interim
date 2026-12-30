package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.assertEquals;

import com.consultar.interim.host.log.RoomPace;
import com.consultar.interim.host.panels.SpeedBars;
import com.consultar.interim.host.session.Speed;
import com.consultar.interim.host.session.SpeedMeter;
import org.junit.jupiter.api.Test;

class SpeedMeterTest {

   private static final double ONE_SECOND = 1000;

   private int                 _second;

   @Test
   void makesNoObjectWhenItMeasuresASecond() {
      final SpeedMeter meter = new SpeedMeter(ONE_SECOND);
      assertEquals(0, ThreadAllocation.allocatedBytesOf(() -> meter.frameRan(5880000L * _second, ONE_SECOND * _second++, ONE_SECOND * _second)));
   }

   @Test
   void aBarKeepsTheSpeedItWasGivenWhenTheMeterMeasuresAgain() {
      final Speed     speed = new Speed(5880000, 1000, 60, 600);
      final SpeedBars bars  = new SpeedBars();
      bars.add(speed);
      final double height = bars.heightOf(0);
      speed.measure(0, 1000, 60, 600);
      assertEquals(height, bars.heightOf(0));
   }

   @Test
   void theSlowestOfARoomKeepsItsSpeedWhenTheMeterMeasuresAgain() {
      final Speed    speed = new Speed(2940000, 1000, 60, 600);
      final RoomPace pace  = new RoomPace(new SystemMillisClock_JavaDesktop());
      pace.ran(0, speed);
      speed.measure(0, 1000, 60, 600);
      assertEquals(2940000, pace.slowest().cycles());
   }

}
