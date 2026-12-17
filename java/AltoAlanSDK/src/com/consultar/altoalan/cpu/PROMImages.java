package com.consultar.altoalan.cpu;

public interface PROMImages {

   void dispose();

   int size(final String prom);

   int read(final String prom, int address);

}
