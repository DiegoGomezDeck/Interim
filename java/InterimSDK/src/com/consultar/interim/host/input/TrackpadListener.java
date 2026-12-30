package com.consultar.interim.host.input;

public interface TrackpadListener {

   void dispose();

   void trackpadMoved(int dx, int dy);

   void trackpadTapped(int fingers);

}
