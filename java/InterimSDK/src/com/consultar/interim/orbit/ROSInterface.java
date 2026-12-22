package com.consultar.interim.orbit;

public interface ROSInterface {

   void dispose();

   void command(short word);

   int statusNibble(int address);

}
