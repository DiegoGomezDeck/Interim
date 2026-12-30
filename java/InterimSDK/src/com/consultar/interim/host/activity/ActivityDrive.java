package com.consultar.interim.host.activity;

import com.consultar.interim.host.panels.MarkedRun;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class ActivityDrive {

   private String               _name;
   private ArrayList<MarkedRun> _lamps;
   private String               _place;

   public ActivityDrive(final String name, final List<MarkedRun> lamps, final String place) {
      _name  = name;
      _lamps = new ArrayList<>(lamps);
      _place = place;
   }

   public final String name() {
      return _name;
   }

   public final List<MarkedRun> lamps() {
      return _lamps;
   }

   public final String place() {
      return _place;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof ActivityDrive)) {
         return false;
      }
      final ActivityDrive other = (ActivityDrive) object;
      return Objects.equals(_name, other._name) && _lamps.equals(other._lamps) && Objects.equals(_place, other._place);
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_name);
      hash = 31 * hash + Objects.hashCode(_lamps);
      hash = 31 * hash + Objects.hashCode(_place);
      return hash;
   }

   public void dispose() {
   }

}
