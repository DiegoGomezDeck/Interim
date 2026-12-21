package com.consultar.interim.system;

import com.consultar.interim.cpu.AltoIConstantPROMs;
import com.consultar.interim.cpu.AltoIMicrocodePROMs;
import com.consultar.interim.cpu.ConstantPROMs;
import com.consultar.interim.cpu.DispatchPROMChip;
import com.consultar.interim.cpu.MicrocodePROMs;
import com.consultar.interim.cpu.NewDispatchPROMChip;
import com.consultar.interim.cpu.SystemType;
import com.consultar.interim.input.AltoIInputDevices;
import com.consultar.interim.input.InputDevices;
import com.consultar.interim.memory.AltoIMainMemory;
import com.consultar.interim.memory.IOArea;
import com.consultar.interim.memory.MainMemory;

public class AltoISystem extends AltoSystem {

   private final AltoIMicrocodePROMs _microcodePROMs   = new AltoIMicrocodePROMs();
   private final AltoIConstantPROMs  _constantPROMs    = new AltoIConstantPROMs();
   private final NewDispatchPROMChip _dispatchPROMChip = new NewDispatchPROMChip();
   private final AltoISystemType     _systemType       = new AltoISystemType();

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
      return new AltoIMainMemory(ioArea);
   }

   @Override
   public InputDevices newInputDevices() {
      return new AltoIInputDevices();
   }

   @Override
   public String promFolder() {
      return "AltoI";
   }

}
