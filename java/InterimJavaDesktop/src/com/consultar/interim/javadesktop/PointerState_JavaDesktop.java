package com.consultar.interim.javadesktop;

interface PointerState_JavaDesktop {

   void pressed(PointerCapture_JavaDesktop capture, int button, int x, int y);

   void released(PointerCapture_JavaDesktop capture, int button);

   void moved(PointerCapture_JavaDesktop capture, int x, int y);

   boolean escapePressed(PointerCapture_JavaDesktop capture);

   void focusLost(PointerCapture_JavaDesktop capture);

}
