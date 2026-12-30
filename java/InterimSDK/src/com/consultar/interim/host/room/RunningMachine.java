package com.consultar.interim.host.room;

import com.consultar.interim.host.session.InterimSession;

public interface RunningMachine {

   void dispose();

   InterimSession session();

   void showPower(boolean on);

}
