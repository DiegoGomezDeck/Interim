package com.consultar.interim.cpu;

public class NoEthernetInterface implements EthernetInterface {

   @Override
   public short rsnf() {
      return Bus.UNDRIVEN;
   }

   @Override
   public void startf(short bus) {
   }

   public void dispose() {
   }

}
