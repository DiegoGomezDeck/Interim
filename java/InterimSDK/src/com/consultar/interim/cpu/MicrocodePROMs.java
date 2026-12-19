package com.consultar.interim.cpu;

public interface MicrocodePROMs {

   void dispose();

   int proms();

   String prom(int index);

   int nibbles();

   int firstAddress(int index);

   int firstBit(int index);

}
