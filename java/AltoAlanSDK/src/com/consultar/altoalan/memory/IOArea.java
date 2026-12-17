package com.consultar.altoalan.memory;

public interface IOArea {

   void dispose();

   short read(int address);

   void write(int address, short word);

}
