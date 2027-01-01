package com.consultar.interim.utilityport;

public interface UtilityPortDevice {

   public static final short UNDRIVEN = (short) 0177777;

   void dispose();

   void outputLatched(long cycle, short word);

   short inputLines(long cycle);

}
