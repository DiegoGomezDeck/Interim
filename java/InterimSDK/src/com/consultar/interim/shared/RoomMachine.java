package com.consultar.interim.shared;

public class RoomMachine {

   private final String  _label;
   private final Run     _run;
   private final boolean _onTheRoomCable;

   public RoomMachine(final String label, final Run run, boolean onTheRoomCable) {
      _label          = label;
      _run            = new Run(run);
      _onTheRoomCable = onTheRoomCable;
   }

   public final String label() {
      return _label;
   }

   public final Run run() {
      return _run;
   }

   public final boolean isOnTheRoomCable() {
      return _onTheRoomCable;
   }

   public void dispose() {
   }

}
