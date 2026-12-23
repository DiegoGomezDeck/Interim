package com.consultar.interim.system;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.cpu.Processor;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.trident.TridentController;
import com.consultar.interim.trident.TridentInputFunctions;
import com.consultar.interim.trident.TridentOutputFunctions;

public class TridentBoard {

   private TridentController      _controller;
   private TridentOutputFunctions _outputFunctions;
   private TridentInputFunctions  _inputFunctions;

   public static boolean hasTask(Task task) {
      return task == Task.TRIDENT_OUTPUT || task == Task.TRIDENT_INPUT;
   }

   public TridentBoard(Scheduler scheduler, PriorityEncoder wakeups) {
      _controller      = new TridentController(scheduler, wakeups);
      _outputFunctions = new TridentOutputFunctions(_controller);
      _inputFunctions  = new TridentInputFunctions(_controller);
   }

   public final void connectTo(Processor processor) {
      processor.connectRAMRelated(Task.TRIDENT_OUTPUT, _outputFunctions);
      processor.connectRAMRelated(Task.TRIDENT_INPUT, _inputFunctions);
      processor.connectSIOBoard(_controller);
      _controller.reset();
   }

   public final void loadPack(int drive, DiskPack pack) {
      _controller.loadPack(drive, pack);
   }

   public final void registerEvents() {
      _controller.registerEvents();
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("Trident");
      _controller.saveTo(writer);
      writer.closeSection();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("Trident");
      _controller.restoreFrom(reader);
      reader.closeSection();
   }

   public void dispose() {
   }

}
