package com.consultar.interim.host.help;

public class CurrentTurn {

   private final TurnOrder _order;
   private int             _number;

   public CurrentTurn(final TurnOrder order) {
      _order  = order;
      _number = 0;
   }

   public final int number() {
      return _number;
   }

   public final void goTo(int turn) {
      _number = turn;
   }

   public final Integer of(int machine) {
      return _order.turnOf(machine, _number);
   }

   public void dispose() {
   }

}
