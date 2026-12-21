package com.consultar.interim.disk;

public interface DiabloModel {

   void dispose();

   long sectorNanoseconds();

   long wordNanoseconds();

   int wordTimes();

   int cylinders();

}
