package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import java.util.concurrent.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

class LaneThreads_JavaDesktopTest {

   private static final boolean ON_THE_CABLE      = true;
   private static final boolean OFF_THE_CABLE     = false;
   private static final double  ONE_MILLI         = 1;
   private static final short   WORD              = 0123;
   private static final long    WAIT_MILLISECONDS = 50;

   private final List<String>      steps        = Collections.synchronizedList(new ArrayList<>());
   private final MillisClockFake   host         = new MillisClockFake();
   private final RoomClock         clock        = new RoomClock(host);
   private final SteppedMachineSpy first        = new SteppedMachineSpy("first", steps);
   private final SteppedMachineSpy second       = new SteppedMachineSpy("second", steps);
   private final CycledMachineSpy  firstCycled  = new CycledMachineSpy();
   private final CycledMachineSpy  secondCycled = new CycledMachineSpy();
   private final FrameTimersFake   timers       = new FrameTimersFake();

   private LaneThreads_JavaDesktop startedWith(final List<RoomLane> lanes) {
      final LaneThreads_JavaDesktop threads = new LaneThreads_JavaDesktop(lanes, timers);
      threads.start(List.of(first, second), List.of(firstCycled, secondCycled), clock);
      return threads;
   }

   @Test
   void itStepsEachLaneAtTheFramesOfATimerOfItsOwnAndNoneAtTheHosts() {
      final LaneThreads_JavaDesktop threads = startedWith(List.of(new RoomLane(0, OFF_THE_CABLE), new RoomLane(1, OFF_THE_CABLE)));
      assertEquals(2, timers.size());
      threads.frame();
      assertEquals(List.of(), steps);
      timers.fire(1);
      assertEquals(List.of("second"), steps);
      timers.fire(0);
      assertEquals(List.of("second", "first"), steps);
   }

   @Test
   void stoppedItStepsNoLaneAgain() {
      final LaneThreads_JavaDesktop threads = startedWith(List.of(new RoomLane(0, OFF_THE_CABLE), new RoomLane(1, OFF_THE_CABLE)));
      threads.stop();
      timers.fire(0);
      timers.fire(1);
      assertEquals(List.of(), steps);
   }

   @Test
   void itAwaitsTheSilenceOfTheRoomsCableForASnapshot() {
      final LaneThreads_JavaDesktop threads = startedWith(List.of(new RoomLane(0, ON_THE_CABLE).with(1)));
      timers.fire(0);
      firstCycled.transceiver().transmit(WORD);
      host.setNowMillis(ONE_MILLI);
      timers.fire(0);
      firstCycled.transceiver().endTransmission();
      assertTrue(secondCycled.transceiver().carrier());
      threads.awaitSilence();
      assertFalse(secondCycled.transceiver().carrier());
   }

   @Test
   void itStepsNoLaneWhileTheHostHasTheRoomLockedTheLaneWaitsForItsLock() throws InterruptedException {
      final LaneThreads_JavaDesktop threads = startedWith(List.of(new RoomLane(0, OFF_THE_CABLE), new RoomLane(1, OFF_THE_CABLE)));
      final CountDownLatch          stepped = new CountDownLatch(1);
      threads.lock().lock();
      final Thread lane = new Thread(() -> {
         timers.fire(0);
         stepped.countDown();
      });
      lane.start();
      assertFalse(stepped.await(WAIT_MILLISECONDS, TimeUnit.MILLISECONDS));
      threads.lock().unlock();
      lane.join();
      assertEquals(List.of("first"), steps);
   }

}
