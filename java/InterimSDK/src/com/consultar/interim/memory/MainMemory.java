package com.consultar.interim.memory;

import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;

public interface MainMemory {

   void dispose();

   short read(int address, Task task, boolean extended);

   void write(int address, short word, Task task, boolean extended);

   void bootstrap();

   void reference(int address, Task task, boolean extended, boolean refresh);

   void clockWAKEPART();

   void connectPARTWakeup(PARTWakeup wakeup);

   void saveTo(SnapshotWriter writer);

   void restoreFrom(SnapshotReader reader);

}
