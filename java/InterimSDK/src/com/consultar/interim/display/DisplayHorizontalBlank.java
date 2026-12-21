package com.consultar.interim.display;

import com.consultar.interim.timing.ScheduledEvent;

public class DisplayHorizontalBlank extends ScheduledEvent {

   private DisplayController _controller;

   public DisplayHorizontalBlank() {
      super();
      _controller = null;
   }

   public final void connect(DisplayController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.horizontalBlankEnd(skew);
   }

}
