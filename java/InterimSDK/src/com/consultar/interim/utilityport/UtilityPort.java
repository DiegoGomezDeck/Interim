package com.consultar.interim.utilityport;

import com.consultar.interim.input.UTILIN;
import com.consultar.interim.memory.IOArea;
import com.consultar.interim.timing.CycleClock;
import com.consultar.interim.timing.NoCycleClock;
import com.consultar.interim.words.Word16;

public class UtilityPort implements IOArea {

   private static final int ADDRESS = 0177016;

   private final IOArea        _devices;
   private NoUtilityPortDevice _noDevice;
   private NoCycleClock        _noCycleClock;
   private UtilityPortDevice   _device;
   private CycleClock          _clock;

   private static boolean isUTILOUT(int address) {
      return address == UtilityPort.ADDRESS;
   }

   public UtilityPort(IOArea devices) {
      _devices      = devices;
      _noDevice     = new NoUtilityPortDevice();
      _noCycleClock = new NoCycleClock();
      _device       = _noDevice;
      _clock        = _noCycleClock;
   }

   public final void plug(UtilityPortDevice device, CycleClock clock) {
      _device = device;
      _clock  = clock;
   }

   @Override
   public short read(int address) {
      final short word = _devices.read(address);
      return UTILIN.isUTILIN(address) ? Word16.fromInt(word & 0xFFFF & (_device.inputLines(_clock.cycles()) & 0xFFFF)) : word;
   }

   @Override
   public void write(int address, short word) {
      if (UtilityPort.isUTILOUT(address)) {
         _device.outputLatched(_clock.cycles(), word);
      }
      else {
         _devices.write(address, word);
      }
   }

   public void dispose() {
   }

}
