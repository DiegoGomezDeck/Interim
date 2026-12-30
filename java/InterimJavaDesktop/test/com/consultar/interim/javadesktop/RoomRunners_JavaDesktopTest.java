package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

class RoomRunners_JavaDesktopTest {

   private static final String TWO = """
         {"name": "Two", "machines": [
           {"label": "Left", "hostAddress": "101", "drive0": null},
           {"label": "Right", "hostAddress": "102", "drive0": null}]}""";
   private static final String ONE = """
         {"name": "One", "machines": [{"label": "Only", "hostAddress": "101", "drive0": null}]}""";

   private final FrameTimersFake timers = new FrameTimersFake();

   @Test
   void aRoomOfOneAltoTakesItsTurnsAtTheFramesOfTheHostAsItDoesOnIOS() {
      assertInstanceOf(HostTurns.class, RoomRunners_JavaDesktop.of(RoomJSON.read("one.json", ONE), timers));
   }

   @Test
   void aRoomOfSeveralAltosRunsEachLaneOnAThreadOfItsOwn() {
      assertInstanceOf(LaneThreads_JavaDesktop.class, RoomRunners_JavaDesktop.of(RoomJSON.read("two.json", TWO), timers));
   }

}
