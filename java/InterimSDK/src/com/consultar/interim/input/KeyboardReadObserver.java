package com.consultar.interim.input;

public interface KeyboardReadObserver {

   void dispose();

   void keyboardWordRead(int word);

}
