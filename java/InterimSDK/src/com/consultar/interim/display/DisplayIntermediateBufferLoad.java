package com.consultar.interim.display;

import com.consultar.interim.timing.ScheduledEvent;

public class DisplayIntermediateBufferLoad extends ScheduledEvent {

   private DisplayController _controller;

   public DisplayIntermediateBufferLoad() {
      super();
      _controller = null;
   }

   public final void connect(DisplayController controller) {
      _controller = controller;
   }

   @Override
   public void fire(long skew) {
      _controller.loadIntermediateBuffer();
   }

}
