package com.consultar.interim.host.session;

import com.consultar.interim.host.activity.AltoHardwareActivity;

public interface InterimSessionHost extends MillisClock, PrintTrayListener {

   void dispose();

   void showFrame();

   void showSpeed(final Speed speed);

   void showActivity(final AltoHardwareActivity activity, boolean halted);

   void showHalt(final String reason, long cycles);

}
