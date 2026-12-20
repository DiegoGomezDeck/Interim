package com.consultar.interim.trident;

public class TridentOutputFunctions extends TridentFunctions {

   public TridentOutputFunctions(TridentController controller) {
      super(controller);
   }

   @Override
   public void block() {
      _controller.blockOutput();
   }

}
