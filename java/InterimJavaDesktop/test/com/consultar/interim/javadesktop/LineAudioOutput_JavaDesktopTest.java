package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;

class LineAudioOutput_JavaDesktopTest {

   private static final short HALF_UP = (short) 0140000;

   private final BlockingPCMLine line = new BlockingPCMLine();

   @Test
   void theAltoIsHeardThroughTheLineOnADaemonThreadOfItsOwn() throws InterruptedException {
      final LineAudioOutput_JavaDesktop output = new LineAudioOutput_JavaDesktop(line);
      output.sink().writeSample(0, HALF_UP);
      output.play();
      final byte[] block = line.firstBlock();
      assertEquals(0x00, block[0]);
      assertEquals(0x40, block[1]);
      assertNotEquals(Thread.currentThread(), line.writer());
      assertTrue(line.writer().isDaemon());
   }

   @Test
   void theAltoWritesIntoTheLockedSinkTheLineRenders() {
      assertInstanceOf(LockedAudioSink_JavaDesktop.class, new LineAudioOutput_JavaDesktop(line).sink());
   }

   @Test
   void closedItsThreadEndsAfterTheBlockItWritesAndClosesTheLine() throws InterruptedException {
      final LineAudioOutput_JavaDesktop output = new LineAudioOutput_JavaDesktop(line);
      output.play();
      line.firstBlock();
      output.close();
      line.drain();
      assertTrue(line.isClosedInTime());
      line.writer().join(5000);
      assertFalse(line.writer().isAlive());
   }

}
