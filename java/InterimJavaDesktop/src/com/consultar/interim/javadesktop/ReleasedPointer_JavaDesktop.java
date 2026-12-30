package com.consultar.interim.javadesktop;

class ReleasedPointer_JavaDesktop implements PointerState_JavaDesktop {

   @Override
   public void pressed(final PointerCapture_JavaDesktop capture, final int button, final int x, final int y) {
      capture.capture(x, y);
   }

   @Override
   public void released(final PointerCapture_JavaDesktop capture, final int button) {
      capture.buttonUp(button);
   }

   @Override
   public void moved(final PointerCapture_JavaDesktop capture, final int x, final int y) {
   }

   @Override
   public boolean escapePressed(final PointerCapture_JavaDesktop capture) {
      return false;
   }

   @Override
   public void focusLost(final PointerCapture_JavaDesktop capture) {
   }

}
