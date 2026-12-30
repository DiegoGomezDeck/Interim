package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.dover.*;

class RoomCommandsSpy implements RoomCommands_JavaDesktop {

   final List<String> commands = new ArrayList<>();

   List<PrintedPage> sheets = List.of();

   private boolean _isPaused = false;

   @Override
   public void pause() {
      commands.add("pause");
      _isPaused = true;
   }

   @Override
   public void resume() {
      commands.add("resume");
      _isPaused = false;
   }

   @Override
   public boolean isPaused() {
      return _isPaused;
   }

   @Override
   public void powerOff(final int machine) {
      commands.add("power off " + machine);
   }

   @Override
   public void powerOn(final int machine) {
      commands.add("power on " + machine);
   }

   @Override
   public List<PrintedPage> printedSheets(final int machine) {
      commands.add("printed sheets " + machine);
      return sheets;
   }

}
