package com.consultar.interim.cpu;

public interface ConstantPROMs {

   void dispose();

   String prom(int index);

   int bits(int dataLines);

}
