package com.consultar.interim.host.room;

import java.util.Objects;

public class AltoDevice {

   private DeviceKind _kind;
   private String     _name;

   public AltoDevice(DeviceKind kind, final String name) {
      _kind = kind;
      _name = name;
   }

   public final DeviceKind kind() {
      return _kind;
   }

   public final String name() {
      return _name;
   }

   public final boolean fitsOnARack() {
      return _kind != DeviceKind.DOVER;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof AltoDevice)) {
         return false;
      }
      final AltoDevice other = (AltoDevice) object;
      return _kind == other._kind && Objects.equals(_name, other._name);
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_kind);
      hash = 31 * hash + Objects.hashCode(_name);
      return hash;
   }

   public void dispose() {
   }

}
