package com.consultar.interim.trident;

import com.consultar.interim.timing.ScheduledEvent;

public class TridentSeekEnd extends ScheduledEvent {

   private TridentDrive _drive;

   public TridentSeekEnd() {
      super();
      _drive = null;
   }

   public final void connect(TridentDrive drive) {
      _drive = drive;
   }

   @Override
   public void fire(long skew) {
      _drive.endSeek();
   }

}
