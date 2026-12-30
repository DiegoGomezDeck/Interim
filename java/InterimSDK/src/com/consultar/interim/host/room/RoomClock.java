package com.consultar.interim.host.room;

import com.consultar.interim.host.session.MillisClock;

public class RoomClock implements MillisClock {

   private final MillisClock _host;
   private boolean           _isPaused;
   private double            _pausedAtMillis;
   private double            _lostMillis;

   public RoomClock(MillisClock host) {
      _host           = host;
      _isPaused       = false;
      _pausedAtMillis = 0;
      _lostMillis     = 0;
   }

   // public RoomClock(final RoomClock unused1) { /* no implementation */ }

   // public final RoomClock operator=(final RoomClock unused1) { /* no implementation */ }

   public final void pause() {
      _pausedAtMillis = nowMillis();
      _isPaused       = true;
   }

   public final void resume() {
      _lostMillis = _host.nowMillis() - nowMillis();
      _isPaused   = false;
   }

   public final boolean isPaused() {
      return _isPaused;
   }

   @Override
   public double nowMillis() {
      return _isPaused ? _pausedAtMillis : _host.nowMillis() - _lostMillis;
   }

   public void dispose() {
   }

}
