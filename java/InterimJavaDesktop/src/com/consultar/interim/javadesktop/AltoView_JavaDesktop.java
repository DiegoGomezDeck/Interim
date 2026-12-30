package com.consultar.interim.javadesktop;

import com.consultar.interim.host.session.*;

public interface AltoView_JavaDesktop {

   void showFrame();

   void showTitle(String title);

   void showPower(boolean on);

   void showSheets(int sheets);

   void showSpeed(Speed speed);

   void showHalt(String reason, long cycles);

}
