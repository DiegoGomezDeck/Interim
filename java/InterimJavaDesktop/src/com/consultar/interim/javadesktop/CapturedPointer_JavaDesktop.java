package com.consultar.interim.javadesktop;

class CapturedPointer_JavaDesktop implements PointerState_JavaDesktop {

   @Override
   public void pressed(final PointerCapture_JavaDesktop capture, final int button, final int x, final int y) {
      capture.buttonDown(button);
   }

   @Override
   public void released(final PointerCapture_JavaDesktop capture, final int button) {
      capture.buttonUp(button);
   }

   @Override
   public void moved(final PointerCapture_JavaDesktop capture, final int x, final int y) {
      capture.moveTo(x, y);
   }

   @Override
   public boolean escapePressed(final PointerCapture_JavaDesktop capture) {
      capture.release();
      return true;
   }

   @Override
   public void focusLost(final PointerCapture_JavaDesktop capture) {
      capture.release();
   }

}
