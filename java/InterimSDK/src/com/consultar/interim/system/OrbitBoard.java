package com.consultar.interim.system;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.cpu.Processor;
import com.consultar.interim.dover.ContrAltoScanLineTiming;
import com.consultar.interim.dover.DoverEngine;
import com.consultar.interim.dover.PageSink;
import com.consultar.interim.dover.SheetObserver;
import com.consultar.interim.dover.TTLROSAdapter;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.orbit.JumperedROSCable;
import com.consultar.interim.orbit.OrbitController;
import com.consultar.interim.orbit.OrbitFunctions;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.Scheduler;

public class OrbitBoard {

   private ContrAltoScanLineTiming _scanLineTiming;
   private DoverEngine             _doverEngine;
   private TTLROSAdapter           _rosAdapter;
   private JumperedROSCable        _jumperedROSCable;
   private OrbitController         _controller;
   private OrbitFunctions          _functions;

   public static boolean hasTask(Task task) {
      return task == Task.ORBIT;
   }

   public OrbitBoard(Scheduler scheduler, PriorityEncoder wakeups) {
      _scanLineTiming   = new ContrAltoScanLineTiming();
      _doverEngine      = new DoverEngine();
      _rosAdapter       = new TTLROSAdapter(_doverEngine, scheduler, _scanLineTiming);
      _jumperedROSCable = new JumperedROSCable();
      _controller       = new OrbitController(scheduler, wakeups, _rosAdapter);
      _functions        = new OrbitFunctions(_controller);
   }

   public final void connectTo(Processor processor) {
      processor.connectRAMRelated(Task.ORBIT, _functions);
      processor.connectSIOBoard(_controller);
      _rosAdapter.connect(_controller.eip());
      _rosAdapter.reset();
      _controller.reset();
   }

   public final void connectPageSink(PageSink pageSink) {
      _doverEngine.connect(pageSink);
   }

   public final void connectSheetObserver(SheetObserver observer) {
      _rosAdapter.connect(observer);
   }

   public final boolean isPrinting() {
      return _rosAdapter.isPrinting();
   }

   public final void jumperROSCable() {
      _controller.connectROS(_jumperedROSCable);
   }

   public final void registerEvents() {
      _controller.registerEvents();
      _rosAdapter.registerEvents();
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("Orbit");
      _controller.saveTo(writer);
      writer.closeSection();
      writer.openSection("ROS adapter");
      _rosAdapter.saveTo(writer);
      writer.closeSection();
      writer.openSection("Dover");
      _doverEngine.saveTo(writer);
      writer.closeSection();
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("Orbit");
      _controller.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("ROS adapter");
      _rosAdapter.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("Dover");
      _doverEngine.restoreFrom(reader);
      reader.closeSection();
   }

   public void dispose() {
   }

}
