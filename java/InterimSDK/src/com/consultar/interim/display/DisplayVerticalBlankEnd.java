package com.consultar.interim.display;

import com.consultar.interim.timing.ScheduledEvent;

public class DisplayVerticalBlankEnd extends ScheduledEvent {

   private DisplayController _controller;

   public DisplayVerticalBlankEnd() {
      super();
      _controller = null;
   }

   public final void connect(DisplayController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.verticalBlankEnd();
   }

}
