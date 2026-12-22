package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class RoomPlan {

   private final String                    _file;
   private final String                    _name;
   private final String                    _description;
   private final String                    _screenshot;
   private final ArrayList<PlannedMachine> _machines;
   private final Background                _background;

   public RoomPlan(final String file, final String name, final String description, final String screenshot, final List<PlannedMachine> machines,
                   final Background background) {
      _file        = file;
      _name        = name;
      _description = description;
      _screenshot  = screenshot;
      _machines    = new ArrayList<>(machines);
      _background  = background;
   }

   public final String file() {
      return _file;
   }

   public final String name() {
      return _name;
   }

   public final String description() {
      return _description;
   }

   @Override
   public String toString() {
      return description();
   }

   public final String screenshot() {
      return _screenshot;
   }

   public final int size() {
      return SharedConversions.toInt(_machines.size());
   }

   public final PlannedMachine machine(int index) {
      return _machines.get(SharedConversions.toIndex(index));
   }

   public final Background background() {
      return _background;
   }

   public void dispose() {
   }

}
