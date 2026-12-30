package com.consultar.interim.host.log;

import com.consultar.interim.host.session.MillisClock;
import com.consultar.interim.host.session.Speed;
import java.util.TreeMap;

public class RoomPace {

   private final MillisClock         _clock;
   private TreeMap<Integer, Speed>   _late;
   private TreeMap<Integer, Boolean> _stopped;
   private boolean                   _isSlow;
   private Double                    _turningSinceMillis;
   private double                    _slowSinceMillis;
   private double                    _slowMillis;

   private void measure(int machine, final Speed speed) {
      _late.remove(machine);
      if (speed.isBelowRealTime()) {
         _late.putIfAbsent(machine, new Speed(speed));
      }
   }

   private boolean turns() {
      if (_late.isEmpty() != _isSlow) {
         _turningSinceMillis = null;
         return false;
      }
      final double nowMillis   = _clock.nowMillis();
      final double sinceMillis = _turningSinceMillis != null ? _turningSinceMillis : nowMillis;
      _turningSinceMillis = sinceMillis;
      if (nowMillis - sinceMillis < GlobalMembersRoomPace.STEADY_MILLIS) {
         return false;
      }
      turn(sinceMillis);
      return true;
   }

   private void turn(double sinceMillis) {
      if (_isSlow) {
         _slowMillis = sinceMillis - _slowSinceMillis;
      }
      else {
         _slowSinceMillis = sinceMillis;
      }
      _isSlow             = !_isSlow;
      _turningSinceMillis = null;
   }

   public RoomPace(MillisClock clock) {
      _clock              = clock;
      _late               = new TreeMap<>();
      _stopped            = new TreeMap<>();
      _isSlow             = false;
      _turningSinceMillis = null;
      _slowSinceMillis    = 0;
      _slowMillis         = 0;
   }

   public final boolean ran(int machine, final Speed speed) {
      if (_stopped.containsKey(machine)) {
         return false;
      }
      measure(machine, speed);
      return turns();
   }

   public final void stopped(int machine) {
      _late.remove(machine);
      _stopped.put(machine, true);
   }

   public final void started(int machine) {
      _stopped.remove(machine);
   }

   public final boolean isSlow() {
      return _isSlow;
   }

   public final double slowMillis() {
      return _slowMillis;
   }

   public final Speed slowest() {
      Speed slowest = null;
      for (final Speed speed : _late.values()) {
         if (slowest == null || speed.realTimeRatio() < slowest.realTimeRatio()) {
            slowest = speed;
         }
      }
      return slowest;
   }

   public void dispose() {
   }

}
