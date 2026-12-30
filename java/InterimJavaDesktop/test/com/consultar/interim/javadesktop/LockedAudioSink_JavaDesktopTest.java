package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.audio.*;

class LockedAudioSink_JavaDesktopTest {

   private static final int  FRAMES_PER_SECOND  = 48000;
   private static final int  FRAME_BY_FRAME     = 800;
   private static final int  BLOCK_FRAMES       = 512;
   private static final int  BURSTS             = 120;
   private static final int  SAMPLES_PER_BURST  = 218;
   private static final int  SAMPLE_CYCLES      = 449;
   private static final long FIRST_SAMPLE_CYCLE = 460070146;
   private static final int  SAWTOOTH_STEP      = 0401;
   private static final int  RENDERS            = 10000;

   private final ResamplingAudioSink         frameByFrame = new ResamplingAudioSink(FRAMES_PER_SECOND);
   private final LockedAudioSink_JavaDesktop locked       = new LockedAudioSink_JavaDesktop(new ResamplingAudioSink(FRAMES_PER_SECOND));
   private final float[]                     block        = new float[BLOCK_FRAMES];

   private void writeSawtoothBurst(final int burst) {
      for (int index = 0; index < SAMPLES_PER_BURST; index++) {
         final int   number = burst * SAMPLES_PER_BURST + index;
         final long  cycle  = FIRST_SAMPLE_CYCLE + (long) number * SAMPLE_CYCLES;
         final short sample = (short) (number * SAWTOOTH_STEP);
         frameByFrame.writeSample(cycle, sample);
         locked.writeSample(cycle, sample);
      }
   }

   private void playFrameByFrame(final List<Float> levels) {
      for (int frame = 0; frame < FRAME_BY_FRAME; frame++) {
         levels.add(frameByFrame.nextLevel());
      }
   }

   private void playInBlocks(final List<Float> levels) {
      for (int first = 0; first < FRAME_BY_FRAME; first += BLOCK_FRAMES) {
         final int frames = Math.min(BLOCK_FRAMES, FRAME_BY_FRAME - first);
         locked.render(block, frames);
         for (int frame = 0; frame < frames; frame++) {
            levels.add(block[frame]);
         }
      }
   }

   private void renderManyBlocks() {
      for (int render = 0; render < RENDERS; render++) {
         locked.render(block, BLOCK_FRAMES);
      }
   }

   @Test
   void itGivesItsResamplingAudioSinkTheSamplesAndRendersInTheBlocksOfALineTheLevelsTheWebPlaysFrameByFrame() {
      final List<Float> webLevels  = new ArrayList<>();
      final List<Float> lineLevels = new ArrayList<>();
      for (int burst = 0; burst < BURSTS; burst++) {
         writeSawtoothBurst(burst);
         playFrameByFrame(webLevels);
         playInBlocks(lineLevels);
      }
      assertEquals(webLevels, lineLevels);
      assertEquals(0.0f, webLevels.getFirst());
      assertNotEquals(0.0f, webLevels.getLast());
   }

   @Test
   void itRendersExactlyTheFramesAskedFor() {
      final float   untouched = 2.0f;
      final float[] levels    = { untouched, untouched, untouched, untouched };
      locked.render(levels, 3);
      assertArrayEquals(new float[] { 0.0f, 0.0f, 0.0f, untouched }, levels);
   }

   @Test
   void renderingMakesNoObject() {
      writeSawtoothBurst(0);
      assertTrue(ThreadAllocation.allocatedBytesOf(this::renderManyBlocks) < RENDERS);
   }

}
