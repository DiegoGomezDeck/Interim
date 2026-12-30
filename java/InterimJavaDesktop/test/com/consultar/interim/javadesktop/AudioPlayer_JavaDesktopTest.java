package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.audio.*;

class AudioPlayer_JavaDesktopTest {

   private static final int   FRAMES_PER_SECOND = 48000;
   private static final int   BLOCK_BYTES       = AudioPlayer_JavaDesktop.BLOCK_FRAMES * SignedPCM16_JavaDesktop.BYTES_PER_FRAME;
   private static final short HALF_UP           = (short) 0140000;
   private static final short HALF_DOWN         = (short) 0040000;
   private static final int   BLOCKS            = 10000;

   private final LockedAudioSink_JavaDesktop sink   = new LockedAudioSink_JavaDesktop(new ResamplingAudioSink(FRAMES_PER_SECOND));
   private final PCMLineSpy                  line   = new PCMLineSpy(BLOCK_BYTES);
   private final AudioPlayer_JavaDesktop     player = new AudioPlayer_JavaDesktop(sink, line);

   private void assertEveryFrameOfTheBlockIs(final int low, final int high) {
      assertEquals(BLOCK_BYTES, line.lastLength);
      for (int frame = 0; frame < AudioPlayer_JavaDesktop.BLOCK_FRAMES; frame++) {
         assertEquals((byte) low, line.lastBytes[frame * SignedPCM16_JavaDesktop.BYTES_PER_FRAME], "frame " + frame);
         assertEquals((byte) high, line.lastBytes[frame * SignedPCM16_JavaDesktop.BYTES_PER_FRAME + 1], "frame " + frame);
      }
   }

   private void playManyBlocks() {
      for (int block = 0; block < BLOCKS; block++) {
         player.playBlock();
      }
   }

   @Test
   void itWritesSilenceToTheLineBeforeTheAltoWritesItsFirstSample() {
      player.playBlock();
      assertEquals(1, line.writes);
      assertEveryFrameOfTheBlockIs(0, 0);
   }

   @Test
   void itWritesToTheLineTheSampleTheAltoWroteLessMidscale() {
      sink.writeSample(0, HALF_UP);
      player.playBlock();
      assertEveryFrameOfTheBlockIs(0, 0x40);
   }

   @Test
   void itRepeatsTheLastSampleWhileTheAltoWritesNoMoreAsTheDACHoldsIt() {
      sink.writeSample(0, HALF_DOWN);
      player.playBlock();
      player.playBlock();
      player.playBlock();
      assertEquals(3, line.writes);
      assertEveryFrameOfTheBlockIs(0, 0xC0);
   }

   @Test
   void stoppedItPlaysNoMoreAndClosesTheLine() {
      player.stop();
      player.run();
      assertEquals(0, line.writes);
      assertEquals(1, line.closes);
   }

   @Test
   void playingABlockMakesNoObject() {
      sink.writeSample(0, HALF_UP);
      assertTrue(ThreadAllocation.allocatedBytesOf(this::playManyBlocks) < BLOCKS);
   }

}
