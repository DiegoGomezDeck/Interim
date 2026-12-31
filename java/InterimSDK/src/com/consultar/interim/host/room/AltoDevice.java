package com.consultar.interim.host.room;

import java.util.Objects;

public class AltoDevice {

   private DeviceKind _kind;
   private String     _name;
   private int        _drive;

   public AltoDevice(DeviceKind kind, final String name) {
      this(kind, name, 0);
   }

   public AltoDevice(DeviceKind kind, final String name, int drive) {
      _kind  = kind;
      _name  = name;
      _drive = drive;
   }

   public final DeviceKind kind() {
      return _kind;
   }

   public final String name() {
      return _name;
   }

   public final int drive() {
      return _drive;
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
      return _kind == other._kind && Objects.equals(_name, other._name) && _drive == other._drive;
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_kind);
      hash = 31 * hash + Objects.hashCode(_name);
      hash = 31 * hash + Integer.hashCode(_drive);
      return hash;
   }

   public void dispose() {
   }

}
