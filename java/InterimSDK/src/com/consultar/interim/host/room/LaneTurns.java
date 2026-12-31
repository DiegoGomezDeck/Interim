package com.consultar.interim.host.room;

import com.consultar.interim.ethernet.EthernetTurns;
import com.consultar.interim.host.session.MillisClock;
import com.consultar.interim.shared.RoomLane;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class LaneTurns {

   private final RoomClock _clock;
   private final CableLane _cableLane;
   private MachineTurns    _turns;

   private static CableLane cableLaneOf(final RoomLane lane, final List<CycledMachine> cycled, MillisClock clock) {
      if (!lane.isOnTheRoomCable()) {
         return null;
      }
      return new CableLane(cycled, clock);
   }

   private static List<SteppedMachine> turnTakersOf(CableLane cableLane, final List<SteppedMachine> stepped) {
      if (cableLane == null) {
         return new ArrayList<>(stepped);
      }
      return new ArrayList<>(Arrays.asList(cableLane));
   }

   public LaneTurns(final RoomLane lane, final List<SteppedMachine> stepped, final List<CycledMachine> cycled, RoomClock clock) {
      _clock     = clock;
      _cableLane = LaneTurns.cableLaneOf(lane, cycled, clock);
      _turns     = new MachineTurns(LaneTurns.turnTakersOf(_cableLane, stepped));
   }

   // public LaneTurns(final LaneTurns unused1) { /* no implementation */ }

   // public final LaneTurns operator=(final LaneTurns unused1) { /* no implementation */ }

   public void dispose() {
      if (_cableLane != null) {
         _cableLane.dispose();
      }
   }

   public final void giveTurnsWith(EthernetTurns turns) {
      if (_cableLane != null) {
         _cableLane.giveTurnsWith(turns);
      }
   }

   public final void step() {
      if (!_clock.isPaused()) {
         _turns.step();
      }
   }

   public final void awaitSilence() {
      if (_cableLane != null) {
         _cableLane.awaitSilence();
      }
   }

}
