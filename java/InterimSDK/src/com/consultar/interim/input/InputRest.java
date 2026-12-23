package com.consultar.interim.input;

public class InputRest implements InputObserver {

   private boolean _known;

   public InputRest() {
      _known = false;
   }

   @Override
   public void inputArrived() {
      _known = false;
   }

   public final void remember() {
      _known = true;
   }

   public final boolean isKnown() {
      return _known;
   }

   public void dispose() {
   }

}
