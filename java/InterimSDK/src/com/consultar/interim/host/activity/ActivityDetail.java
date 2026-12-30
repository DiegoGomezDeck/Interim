package com.consultar.interim.host.activity;

import java.util.Objects;

public class ActivityDetail {

   private String _name;
   private String _value;

   public ActivityDetail(final String name, final String value) {
      _name  = name;
      _value = value;
   }

   public final String name() {
      return _name;
   }

   public final String value() {
      return _value;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof ActivityDetail)) {
         return false;
      }
      final ActivityDetail other = (ActivityDetail) object;
      return Objects.equals(_name, other._name) && Objects.equals(_value, other._value);
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_name);
      hash = 31 * hash + Objects.hashCode(_value);
      return hash;
   }

   public void dispose() {
   }

}
