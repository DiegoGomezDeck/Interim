package com.consultar.altoalan.memory;

import com.consultar.altoalan.cpu.Task;

public interface MemoryInterface {

   void dispose();

   short mar();

   boolean isReadyForMAR();

   boolean isReadyForReadMD();

   boolean isReadyForLoadMD();

   void loadMAR(short address, Task task, boolean extended);

   void cycle();

   short readMD();

   void loadMD(short word);

}
