package com.consultar.interim.host.activity;

import java.util.Objects;

public class ActivityGroup {

   private String _name;
   private int    _percent;

   public ActivityGroup(final String name, int percent) {
      _name    = name;
      _percent = percent;
   }

   public final String name() {
      return _name;
   }

   public final int percent() {
      return _percent;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof ActivityGroup)) {
         return false;
      }
      final ActivityGroup other = (ActivityGroup) object;
      return Objects.equals(_name, other._name) && _percent == other._percent;
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_name);
      hash = 31 * hash + Integer.hashCode(_percent);
      return hash;
   }

   public void dispose() {
   }

}
