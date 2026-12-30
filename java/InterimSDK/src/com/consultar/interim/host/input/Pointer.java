package com.consultar.interim.host.input;

public interface Pointer {

   void dispose();

   void moveTo(int x, int y);

   void yieldMouse();

}
