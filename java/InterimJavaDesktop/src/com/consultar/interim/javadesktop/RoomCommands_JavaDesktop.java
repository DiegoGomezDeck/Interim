package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.dover.*;

public interface RoomCommands_JavaDesktop {

   void pause();

   void resume();

   boolean isPaused();

   void powerOff(int machine);

   void powerOn(int machine);

   List<PrintedPage> printedSheets(int machine);

}
