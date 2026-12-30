package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.shared.*;

public class LaneThreads_JavaDesktop implements RoomRunner {

   private final List<RoomLane>               _lanes;
   private final FrameTimers_JavaDesktop      _timers;
   private final LaneLocks_JavaDesktop        _locks;
   private final List<LaneThread_JavaDesktop> _threads = new ArrayList<>();

   public LaneThreads_JavaDesktop(final List<RoomLane> lanes, final FrameTimers_JavaDesktop timers) {
      _lanes  = List.copyOf(lanes);
      _timers = timers;
      _locks  = new LaneLocks_JavaDesktop(lanes.size());
   }

   @Override
   public void dispose() {
   }

   @Override
   public RoomLock lock() {
      return _locks;
   }

   @Override
   public void start(final List<SteppedMachine> stepped, final List<CycledMachine> cycled, final RoomClock clock) {
      for (int lane = 0; lane < _lanes.size(); lane++) {
         final RoomLane roomLane = _lanes.get(lane);
         _threads.add(new LaneThread_JavaDesktop(roomLane, LaneMachines.stepped(roomLane, stepped), LaneMachines.cycled(roomLane, cycled), clock, _locks.lane(lane), _timers));
      }
      for (final LaneThread_JavaDesktop thread : _threads) {
         thread.start();
      }
   }

   @Override
   public void frame() {
   }

   @Override
   public void awaitSilence() {
      for (final LaneThread_JavaDesktop thread : _threads) {
         thread.awaitSilence();
      }
   }

   @Override
   public void stop() {
      for (final LaneThread_JavaDesktop thread : _threads) {
         thread.stop();
      }
   }

}
