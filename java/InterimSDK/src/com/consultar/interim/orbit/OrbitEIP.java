package com.consultar.interim.orbit;

public class OrbitEIP implements EIPInterface {

   private OrbitController _controller;

   public OrbitEIP() {
      _controller = null;
   }

   public final void connect(OrbitController controller) {
      _controller = controller;
   }

   @Override
   public boolean slotTake() {
      return _controller.slotTake();
   }

   @Override
   public int fa() {
      return _controller.fa();
   }

   @Override
   public short outputData() {
      return _controller.outputData();
   }

   public void dispose() {
   }

}
