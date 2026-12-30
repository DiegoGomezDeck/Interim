package com.consultar.interim.host.input;

import com.consultar.interim.host.panels.PagePoint;
import com.consultar.interim.shared.SharedConversions;
import java.util.TreeMap;

public class Trackpad {

   public static final double TAP_MILLIS = 300;
   public static final double TAP_REACH  = 16;

   private final TrackpadListener      _listener;
   private TreeMap<Integer, PagePoint> _places;
   private int                         _fingers;
   private PagePoint                   _place;
   private double                      _beganMillis;
   private boolean                     _mayBeTap;

   private void beginGesture(double millis) {
      _places.clear();
      _fingers     = 0;
      _beganMillis = millis;
      _mayBeTap    = true;
   }

   private boolean isFollowed(int finger) {
      return _places.containsKey(finger);
   }

   private boolean isTapSoFar(int finger, final PagePoint place, double millis) {
      return _mayBeTap && isSoon(millis) && isWithinReach(finger, place);
   }

   private boolean isSoon(double millis) {
      return millis - _beganMillis <= Trackpad.TAP_MILLIS;
   }

   private boolean isWithinReach(int finger, final PagePoint place) {
      final PagePoint began = _places.get(finger);
      return Math.hypot(place.x() - began.x(), place.y() - began.y()) < Trackpad.TAP_REACH;
   }

   private void drag(final PagePoint place) {
      final int dx = SharedConversions.truncated(place.x() - _place.x());
      final int dy = SharedConversions.truncated(place.y() - _place.y());
      if (dx == 0 && dy == 0) {
         return;
      }
      _place = new PagePoint(_place.x() + dx, _place.y() + dy);
      _listener.trackpadMoved(dx, dy);
   }

   public Trackpad(TrackpadListener listener) {
      _listener    = listener;
      _places      = new TreeMap<>();
      _fingers     = 0;
      _place       = new PagePoint(0, 0);
      _beganMillis = 0;
      _mayBeTap    = false;
   }

   public final void began(int finger, final PagePoint place, double millis) {
      if (_places.isEmpty() || !isSoon(millis)) {
         beginGesture(millis);
      }
      _places.remove(finger);
      _places.putIfAbsent(finger, place);
      _fingers++;
      _place = place;
   }

   public final void moved(int finger, final PagePoint place, double millis) {
      if (!isFollowed(finger) || isTapSoFar(finger, place, millis)) {
         return;
      }
      if (_mayBeTap) {
         _mayBeTap = false;
         _place    = place;
         return;
      }
      if (_fingers == 1) {
         drag(place);
      }
   }

   public final void ended(int finger, double millis) {
      if (_places.remove(finger) != null && _places.isEmpty() && _mayBeTap && isSoon(millis)) {
         _listener.trackpadTapped(_fingers);
      }
   }

   public final void cancelled(int finger) {
      if (_places.remove(finger) != null) {
         _mayBeTap = false;
      }
   }

   public void dispose() {
   }

}
