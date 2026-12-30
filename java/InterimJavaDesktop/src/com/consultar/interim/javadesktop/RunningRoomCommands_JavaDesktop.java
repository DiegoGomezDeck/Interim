package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.dover.*;
import com.consultar.interim.host.room.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.shared.*;

public class RunningRoomCommands_JavaDesktop implements RoomCommands_JavaDesktop {

   private final Room                             _room;
   private final List<InterimMachine_JavaDesktop> _machines;
   private final RunningRoom                      _running;
   private final RoomLock                         _lock;

   public RunningRoomCommands_JavaDesktop(final Room room, final List<InterimMachine_JavaDesktop> machines, final RunningRoom running, final RoomLock lock) {
      _room     = room;
      _machines = machines;
      _running  = running;
      _lock     = lock;
   }

   @Override
   public void pause() {
      _running.pause();
   }

   @Override
   public void resume() {
      _running.resume();
   }

   @Override
   public boolean isPaused() {
      return _running.isPaused();
   }

   @Override
   public void powerOff(final int machine) {
      _running.powerOff(machine);
   }

   @Override
   public void powerOn(final int machine) {
      _running.powerOn(machine);
   }

   @Override
   public List<PrintedPage> printedSheets(final int machine) {
      final PrintTray         tray   = _machines.get(machine).session().printTray();
      final Run               run    = _room.machine(machine).run();
      final List<PrintedPage> sheets = new ArrayList<>();
      _lock.lock();
      try {
         sheets.addAll(tray.sheetsPrintedBy(run));
      }
      finally {
         _lock.unlock();
      }
      return sheets;
   }

}
