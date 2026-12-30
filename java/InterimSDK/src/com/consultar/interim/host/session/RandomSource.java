package com.consultar.interim.host.session;

public interface RandomSource {

   void dispose();

   int below(int bound);

}
