package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.Objects;

public class DeviceLight {

   private int        _machine;
   private int        _light;
   private PageRect   _lamp;
   private SoundWaves _waves;

   public DeviceLight(int machine, int light, final PageRect lamp) {
      _machine = machine;
      _light   = light;
      _lamp    = lamp;
      _waves   = SoundWaves.none();
   }

   public DeviceLight(int machine, int light, final PageRect lamp, final SoundWaves waves) {
      _machine = machine;
      _light   = light;
      _lamp    = lamp;
      _waves   = waves;
   }

   public final int machine() {
      return _machine;
   }

   public final int light() {
      return _light;
   }

   public final PageRect lamp() {
      return _lamp;
   }

   public final boolean hasWaves() {
      return _waves.farthest() > 0;
   }

   public final SoundWaves waves() {
      return _waves;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof DeviceLight)) {
         return false;
      }
      final DeviceLight other = (DeviceLight) object;
      return _machine == other._machine && _light == other._light && _lamp.equals(other._lamp) && _waves.equals(other._waves);
   }

   @Override
   public int hashCode() {
      int hash = Integer.hashCode(_machine);
      hash = 31 * hash + Integer.hashCode(_light);
      hash = 31 * hash + Objects.hashCode(_lamp);
      hash = 31 * hash + Objects.hashCode(_waves);
      return hash;
   }

   public void dispose() {
   }

}
