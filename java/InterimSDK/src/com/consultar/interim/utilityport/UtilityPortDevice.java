package com.consultar.interim.utilityport;

public interface UtilityPortDevice {

   void dispose();

   void outputLatched(long cycle, short word);

}
