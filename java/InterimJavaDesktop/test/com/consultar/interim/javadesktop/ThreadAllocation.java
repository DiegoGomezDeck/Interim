package com.consultar.interim.javadesktop;

import java.lang.management.*;

class ThreadAllocation {

   static long allocatedBytesOf(final Runnable work) {
      final com.sun.management.ThreadMXBean thread = (com.sun.management.ThreadMXBean) ManagementFactory.getThreadMXBean();
      work.run();
      final long before = thread.getCurrentThreadAllocatedBytes();
      work.run();
      return thread.getCurrentThreadAllocatedBytes() - before;
   }

}
