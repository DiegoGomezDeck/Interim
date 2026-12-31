package com.consultar.interim.host.room;

import com.consultar.interim.host.panels.PageRect;
import java.util.ArrayList;
import java.util.List;

public class CableLevels {

   private final ScreenPlacement    _placement;
   private final double             _above;
   private ArrayList<List<Integer>> _rows;

   private double over(int machine) {
      return _placement.topOf(machine) - _above;
   }

   private List<Integer> fromTheHighest() {
      ArrayList<Integer> machines = new ArrayList<>();
      for (int machine : _placement.machines()) {
         machines.add(machine);
         for (int place = machines.size() - 1; place > 0 && over(machine) < over(machines.get(place - 1)); place--) {
            machines.set(place, machines.get(place - 1));
            machines.set(place - 1, machine);
         }
      }
      return machines;
   }

   private boolean isUnderAnother(int machine) {
      final PageRect body = _placement.framesOf(machine).body();
      for (int other : _placement.machines()) {
         final PageRect above = _placement.framesOf(other).body();
         if (above.maxY() <= body.minY() && above.minX() < body.maxX() && body.minX() < above.maxX()) {
            return true;
         }
      }
      return false;
   }

   private boolean standsBeside(int machine, final List<Integer> row) {
      for (int other : row) {
         if (over(machine) < _placement.framesOf(other).body().maxY()) {
            return !isUnderAnother(machine);
         }
      }
      return false;
   }

   public CableLevels(final ScreenPlacement placement, double above) {
      _placement = placement;
      _above     = above;
      _rows      = new ArrayList<>();
      for (int machine : fromTheHighest()) {
         if (_rows.isEmpty() || !(over(machine) == over(_rows.get(_rows.size() - 1).get(0)) || standsBeside(machine, _rows.get(_rows.size() - 1)))) {
            _rows.add(new ArrayList<>());
         }
         _rows.get(_rows.size() - 1).add(machine);
      }
   }

   public final List<List<Integer>> rows() {
      return _rows;
   }

   public final double levelOf(int machine) {
      for (final List<Integer> row : _rows) {
         for (int other : row) {
            if (other == machine) {
               return over(row.get(0));
            }
         }
      }
      return over(machine);
   }

   public final boolean runsBelow(int machine) {
      final PageRect body = _placement.framesOf(machine).body();
      for (final List<Integer> row : _rows) {
         if (over(row.get(0)) > body.minY() && over(row.get(0)) < body.maxY()) {
            return true;
         }
      }
      return false;
   }

   public void dispose() {
   }

}
