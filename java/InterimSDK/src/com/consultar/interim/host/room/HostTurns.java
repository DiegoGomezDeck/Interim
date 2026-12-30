package com.consultar.interim.host.room;

import com.consultar.interim.shared.RoomLane;
import java.util.ArrayList;
import java.util.List;

public class HostTurns implements RoomRunner {

   private final ArrayList<RoomLane> _lanes;
   private NoRoomLock                _lock;
   private ArrayList<LaneTurns>      _turns;

   public HostTurns(final List<RoomLane> lanes) {
      _lanes = new ArrayList<>(lanes);
      _lock  = new NoRoomLock();
      _turns = new ArrayList<>();
   }

   // public HostTurns(final HostTurns unused1) { /* no implementation */ }

   // public final HostTurns operator=(final HostTurns unused1) { /* no implementation */ }

   public void dispose() {
      for (final LaneTurns turns : _turns) {
         if (turns != null) {
            turns.dispose();
         }
      }
   }

   @Override
   public RoomLock lock() {
      return _lock;
   }

   @Override
   public void start(final List<SteppedMachine> stepped, final List<CycledMachine> cycled, RoomClock clock) {
      for (final RoomLane lane : _lanes) {
         _turns.add(new LaneTurns(lane, LaneMachines.stepped(lane, stepped), LaneMachines.cycled(lane, cycled), clock));
      }
   }

   @Override
   public void frame() {
      for (final LaneTurns turns : _turns) {
         turns.step();
      }
   }

   @Override
   public void awaitSilence() {
      for (final LaneTurns turns : _turns) {
         turns.awaitSilence();
      }
   }

   @Override
   public void stop() {
   }

}
