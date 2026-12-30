package com.consultar.interim.host.panels;

import com.consultar.interim.input.KeysetKey;

public interface KeysetListener {

   void dispose();

   void keysetKeyDown(KeysetKey key);

   void keysetKeyUp(KeysetKey key);

}
