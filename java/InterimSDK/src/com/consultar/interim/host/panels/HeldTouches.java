package com.consultar.interim.host.panels;

import java.util.TreeMap;

public class HeldTouches {

   private TreeMap<Long, Integer> _held;

   public HeldTouches() {
      _held = new TreeMap<>();
   }

   public final void began(long touch, int button, ButtonListener listener) {
      if (!isHeld(button)) {
         listener.buttonDown(button);
      }
      _held.put(touch, button);
   }

   public final void ended(long touch, ButtonListener listener) {
      if (!_held.containsKey(touch)) {
         return;
      }
      final int button = _held.get(touch);
      _held.remove(touch);
      if (!isHeld(button)) {
         listener.buttonUp(button);
      }
   }

   public final boolean isHeld(int button) {
      for (final int heldButton : _held.values()) {
         if (heldButton == button) {
            return true;
         }
      }
      return false;
   }

   public void dispose() {
   }

}
