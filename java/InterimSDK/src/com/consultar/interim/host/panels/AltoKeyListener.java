package com.consultar.interim.host.panels;

import com.consultar.interim.input.AltoKey;

public interface AltoKeyListener {

   void dispose();

   void altoKeyDown(AltoKey key);

   void altoKeyUp(AltoKey key);

}
