package com.consultar.interim.ethernet;

public class OrderedEthernetTurns implements EthernetTurns {

   @Override
   public void take(EthernetStations stations, int cycles) {
      for (int station = 0; station < stations.size(); station++) {
         stations.takeTurn(station, cycles);
      }
   }

   public void dispose() {
   }

}
