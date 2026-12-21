package com.consultar.interim.shared;

public class RoomMachine {

   private final String _label;
   private final Run    _run;

   public RoomMachine(final String label, final Run run) {
      _label = label;
      _run   = new Run(run);
   }

   public final String label() {
      return _label;
   }

   public final Run run() {
      return _run;
   }

   public void dispose() {
   }

}
