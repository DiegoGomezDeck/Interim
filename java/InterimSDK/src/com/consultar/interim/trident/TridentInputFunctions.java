package com.consultar.interim.trident;

public class TridentInputFunctions extends TridentFunctions {

   public TridentInputFunctions(TridentController controller) {
      super(controller);
   }

   @Override
   public void block() {
      _controller.blockInput();
   }

}
