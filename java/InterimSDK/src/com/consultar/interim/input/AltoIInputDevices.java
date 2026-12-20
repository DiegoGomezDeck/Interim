package com.consultar.interim.input;

public class AltoIInputDevices extends InputDevices {

   public AltoIInputDevices() {
      super(UTILIN.ALTO_I_IDLE);
   }

   @Override
   public short read(int address) {
      if (XBUS.isXBUS(address)) {
         return InputDevices.UNMAPPED;
      }
      return super.read(address);
   }

}
