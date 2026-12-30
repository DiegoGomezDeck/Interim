package com.consultar.interim.host.panels;

import com.consultar.interim.input.AltoKey;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;
import java.util.TreeMap;

public class AltoKeyTouches {

   private final AltoKeyListener        _listener;
   private TreeMap<Long, List<AltoKey>> _held;

   public AltoKeyTouches(AltoKeyListener listener) {
      _listener = listener;
      _held     = new TreeMap<>();
   }

   public final void began(long touch, final PagePoint point, final AltoKeyboardLayout layout) {
      final List<AltoKey> keys = layout.keysAt(point);
      if (keys.isEmpty()) {
         return;
      }
      for (final AltoKey key : keys) {
         if (!isHeld(key)) {
            _listener.altoKeyDown(key);
         }
      }
      _held.put(touch, new ArrayList<>(keys));
   }

   public final void ended(long touch) {
      if (!_held.containsKey(touch)) {
         return;
      }
      final ArrayList<AltoKey> keys = new ArrayList<>(_held.get(touch));
      _held.remove(touch);
      for (int index = SharedConversions.toInt(keys.size()) - 1; index >= 0; index--) {
         final AltoKey key = keys.get(SharedConversions.toIndex(index));
         if (!isHeld(key)) {
            _listener.altoKeyUp(key);
         }
      }
   }

   public final boolean isHeld(AltoKey key) {
      for (final List<AltoKey> keys : _held.values()) {
         for (final AltoKey held : keys) {
            if (held == key) {
               return true;
            }
         }
      }
      return false;
   }

   public final boolean isAbortHeld() {
      for (final AltoKey key : AltoKeyboardLayout.abortChord()) {
         if (!isHeld(key)) {
            return false;
         }
      }
      return true;
   }

   public void dispose() {
   }

}
