package com.consultar.interim.host.room;

public interface RoomLockObserver {

   void dispose();

   void hostWaited(double millis);

}
