package com.consultar.interim.host.input;

import com.consultar.interim.memory.MainMemory;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.words.Word16;

public class MouseLocation {

   private static final int MOUSEX = 0424;
   private static final int MOUSEY = 0425;

   private final MainMemory _mainMemory;

   public MouseLocation(MainMemory mainMemory) {
      _mainMemory = mainMemory;
   }

   public final int x() {
      return Word16.toSigned(_mainMemory.read(MouseLocation.MOUSEX, Task.MRT, GlobalMembersMouseLocation.NOT_EXTENDED));
   }

   public final int y() {
      return Word16.toSigned(_mainMemory.read(MouseLocation.MOUSEY, Task.MRT, GlobalMembersMouseLocation.NOT_EXTENDED));
   }

   public void dispose() {
   }

}
