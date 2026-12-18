package com.consultar.altoalan.cpu;

public interface ConstantPROMs {

   void dispose();

   String prom(int index);

   int bits(int dataLines);

}
