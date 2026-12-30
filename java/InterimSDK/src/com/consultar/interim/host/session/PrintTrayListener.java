package com.consultar.interim.host.session;

public interface PrintTrayListener {

   void dispose();

   void pagePrinted(final PrintTray tray);

}
