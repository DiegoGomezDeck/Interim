package com.consultar.interim.ethernet;

import com.consultar.interim.display.MRTWakeupObserver;

public class EthernetCountdownWakeup implements MRTWakeupObserver {

   private EthernetController _controller;

   public EthernetCountdownWakeup() {
      _controller = null;
   }

   public final void connect(EthernetController controller) {
      _controller = controller;
   }

   @Override
   public void mrtWakeup() {
      _controller.mrtWakeup();
   }

   public void dispose() {
   }

}
