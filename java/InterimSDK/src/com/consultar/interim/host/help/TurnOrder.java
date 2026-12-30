package com.consultar.interim.host.help;

import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class TurnOrder {

   private final ArrayList<Integer> _machines;

   private int size() {
      return SharedConversions.toInt(_machines.size());
   }

   public TurnOrder(final List<Integer> machines) {
      _machines = new ArrayList<>(machines);
   }

   public final Integer turnOf(int machine, int current) {
      Integer last = null;
      for (int turn = 0; turn < size(); turn++) {
         if (_machines.get(SharedConversions.toIndex(turn)) == machine) {
            last = turn;
            if (turn >= current) {
               return turn;
            }
         }
      }
      return last;
   }

   public void dispose() {
   }

}
