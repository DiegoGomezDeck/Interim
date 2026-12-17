package com.consultar.altoalan.system;

import com.consultar.altoalan.cpu.ConstantMemory;
import com.consultar.altoalan.cpu.MicroInstructionMemory;
import com.consultar.altoalan.cpu.Processor;
import com.consultar.altoalan.cpu.Task;
import com.consultar.altoalan.disk.DiskController;
import com.consultar.altoalan.disk.DiskPack;
import com.consultar.altoalan.disk.KSECFunctions;
import com.consultar.altoalan.disk.KWDFunctions;
import com.consultar.altoalan.memory.IOArea;
import com.consultar.altoalan.memory.MainMemory;
import com.consultar.altoalan.timing.Scheduler;

public class AltoII {

   private MainMemory     _mainMemory;
   private Processor      _processor;
   private Scheduler      _scheduler;
   private DiskController _diskController;
   private KSECFunctions  _ksecFunctions;
   private KWDFunctions   _kwdFunctions;

   public AltoII(MicroInstructionMemory microInstructionMemory, ConstantMemory constantMemory, IOArea ioArea) {
      _mainMemory     = new MainMemory(ioArea);
      _processor      = new Processor(microInstructionMemory, constantMemory, _mainMemory);
      _scheduler      = new Scheduler();
      _diskController = new DiskController(_scheduler, _processor.priorityEncoder());
      _ksecFunctions  = new KSECFunctions(_diskController);
      _kwdFunctions   = new KWDFunctions(_diskController);
      _processor.connect(Task.KSEC, _ksecFunctions);
      _processor.connect(Task.KWD, _kwdFunctions);
      _diskController.reset();
   }

   public final Processor processor() {
      return _processor;
   }

   public final MainMemory mainMemory() {
      return _mainMemory;
   }

   public final void loadPack(int drive, DiskPack pack) {
      _diskController.loadPack(drive, pack);
   }

   public final void cycle() {
      _processor.cycle();
      _scheduler.cycle();
   }

   public void dispose() {
   }

}
