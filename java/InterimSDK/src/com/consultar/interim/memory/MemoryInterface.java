package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;

public interface MemoryInterface {

   void dispose();

   short mar();

   boolean isReadyForMAR();

   boolean isReadyForReadMD();

   boolean isReadyForLoadMD();

   void loadMAR(short address, Task task, boolean extended, boolean refresh);

   void cycle();

   short readMD();

   void loadMD(short word);

}
