package com.consultar.interim.host.panels;

import com.consultar.interim.input.KeysetKey;

public class KeysetTouches implements ButtonListener {

   private final KeysetListener _listener;
   private HeldTouches          _held;

   public KeysetTouches(KeysetListener listener) {
      _listener = listener;
      _held     = new HeldTouches();
   }

   public final void began(long touch, final PagePoint point, final KeysetLayout layout) {
      final KeysetKey key = layout.keyAt(point);
      if (key != null) {
         _held.began(touch, key.getValue(), this);
      }
   }

   public final void ended(long touch) {
      _held.ended(touch, this);
   }

   @Override
   public void buttonDown(int button) {
      _listener.keysetKeyDown(KeysetKey.forValue(button));
   }

   @Override
   public void buttonUp(int button) {
      _listener.keysetKeyUp(KeysetKey.forValue(button));
   }

   public final boolean isHeld(KeysetKey key) {
      return _held.isHeld(key.getValue());
   }

   public void dispose() {
   }

}
