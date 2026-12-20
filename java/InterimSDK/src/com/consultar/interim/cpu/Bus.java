package com.consultar.interim.cpu;

import com.consultar.interim.words.Word16;

public class Bus {

   public static final short  UNDRIVEN   = (short) 0177777;
   private static final short ZERO       = (short) 0;
   private static final short IDLE_MOUSE = (short) 0177760;

   private IdleMouse _idleMouse;
   private Mouse     _mouse;

   public Bus() {
      _idleMouse = new IdleMouse();
      _mouse     = _idleMouse;
   }

   public final void connectMouse(Mouse mouse) {
      _mouse = mouse;
   }

   public final short drive(BusSource bs, short r) {
      switch (bs) {
      case READ_R:
         return r;
      case LOAD_R:
         return Bus.ZERO;
      case NONE:
         return Bus.UNDRIVEN;
      case READ_MOUSE:
         return Word16.fromInt(Bus.IDLE_MOUSE & 0xFFFF | _mouse.readMouse());
      default:
         throw new RuntimeException("bus source not emulated yet");
      }
   }

   public void dispose() {
   }

}
