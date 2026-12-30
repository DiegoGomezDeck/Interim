package com.consultar.interim.host.session;

public interface MillisClock {

   void dispose();

   double nowMillis();

}
