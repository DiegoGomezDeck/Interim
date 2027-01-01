package com.consultar.interim.host.room;

import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;

public class RoomPacks {

   private final Room        _room;
   private ArrayList<String> _drives0;
   private ArrayList<String> _drives1;

   public RoomPacks(final Room room) {
      _room    = room;
      _drives0 = new ArrayList<>();
      _drives1 = new ArrayList<>();
      for (int machine = 0; machine < room.size(); machine++) {
         _drives0.add(room.machine(machine).run().drive0());
         _drives1.add(room.machine(machine).run().drive1());
      }
   }

   public final void change(int machine, DiskUnit unit, final String pack) {
      if (unit == DiskUnit.DP0) {
         _drives0.set(SharedConversions.toIndex(machine), pack);
      }
      else {
         _drives1.set(SharedConversions.toIndex(machine), pack);
      }
   }

   public final RoomWiring wiring() {
      ArrayList<Run> runs = new ArrayList<>();
      for (int machine = 0; machine < _room.size(); machine++) {
         final int index = SharedConversions.toIndex(machine);
         runs.add(_room.machine(machine).run().withPacks(_drives0.get(index), _drives1.get(index)));
      }
      return RoomWiring.of(_room, runs);
   }

   public void dispose() {
   }

}
