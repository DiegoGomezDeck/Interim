package com.consultar.interim.javadesktop;

import com.consultar.interim.ethernet.*;
import com.consultar.interim.host.room.*;

class CycledMachineSpy implements CycledMachine {

   private EthernetTransceiver _transceiver = null;

   EthernetTransceiver transceiver() {
      return _transceiver;
   }

   @Override
   public void dispose() {
   }

   @Override
   public void plugInto(final EthernetTransceiver transceiver) {
      _transceiver = transceiver;
   }

   @Override
   public void cycle() {
   }

   @Override
   public boolean isHalted() {
      return false;
   }

   @Override
   public void startFrame(final double startMillis) {
   }

   @Override
   public void endFrame() {
   }

}
