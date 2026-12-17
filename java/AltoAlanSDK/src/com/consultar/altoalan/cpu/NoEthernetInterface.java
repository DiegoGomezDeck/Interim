package com.consultar.altoalan.cpu;

public class NoEthernetInterface implements EthernetInterface {

   private static final short UNDRIVEN_BUS = (short) 0177777;

   @Override
   public short rsnf() {
      return NoEthernetInterface.UNDRIVEN_BUS;
   }

   @Override
   public void startf(short bus) {
   }

   public void dispose() {
   }

}
