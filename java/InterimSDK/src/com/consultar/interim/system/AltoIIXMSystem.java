package com.consultar.interim.system;

import com.consultar.interim.cpu.AltoIIConstantPROMs;
import com.consultar.interim.cpu.AltoIIMicrocodePROMs;
import com.consultar.interim.cpu.ConstantPROMs;
import com.consultar.interim.cpu.DispatchPROMChip;
import com.consultar.interim.cpu.MicrocodePROMs;
import com.consultar.interim.cpu.OldDispatchPROMChip;
import com.consultar.interim.cpu.SystemType;
import com.consultar.interim.input.InputDevices;
import com.consultar.interim.memory.IOArea;
import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.memory.XMMainMemory;

public class AltoIIXMSystem extends AltoSystem {

   private final AltoIIMicrocodePROMs _microcodePROMs   = new AltoIIMicrocodePROMs();
   private final AltoIIConstantPROMs  _constantPROMs    = new AltoIIConstantPROMs();
   private final OldDispatchPROMChip  _dispatchPROMChip = new OldDispatchPROMChip();
   private final AltoIIXMSystemType   _systemType       = new AltoIIXMSystemType();

   @Override
   public MicrocodePROMs microcodePROMs() {
      return _microcodePROMs;
   }

   @Override
   public ConstantPROMs constantPROMs() {
      return _constantPROMs;
   }

   @Override
   public DispatchPROMChip dispatchPROMChip() {
      return _dispatchPROMChip;
   }

   @Override
   public SystemType systemType() {
      return _systemType;
   }

   @Override
   public MainMemory newMainMemory(IOArea ioArea) {
      return new XMMainMemory(ioArea);
   }

   @Override
   public InputDevices newInputDevices() {
      return new InputDevices();
   }

   @Override
   public String promFolder() {
      return "AltoII";
   }

}
