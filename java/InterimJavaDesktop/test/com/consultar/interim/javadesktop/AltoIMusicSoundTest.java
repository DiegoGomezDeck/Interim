package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import org.junit.jupiter.api.*;
import com.consultar.interim.host.audio.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.input.*;

class AltoIMusicSoundTest {

   private static final double STEP_MILLIS      = 20;
   private static final int    FRAMES_PER_MILLI = LineAudioOutput_JavaDesktop.FRAMES_PER_SECOND / 1000;
   private static final long   LF_DOWN          = 424000000;
   private static final long   LF_UP            = 425000000;
   private static final long   CYCLES           = 480000000;
   private static final int    CPP_SAMPLES      = 39772;
   private static final int    CPP_SAMPLES_HASH = 0xC0386D77;
   private static final long   CPP_FRAMES       = 3919360;
   private static final long   CPP_SOUNDING     = 141028;
   private static final int    CPP_PCM_HASH     = 0x2524BCAC;

   private final ClockedSessionHost          host    = new ClockedSessionHost();
   private final LockedAudioSink_JavaDesktop locked  = new LockedAudioSink_JavaDesktop(new ResamplingAudioSink(LineAudioOutput_JavaDesktop.FRAMES_PER_SECOND));
   private final HashingAudioSink            samples = new HashingAudioSink(locked);
   private final HashingPCMLine              line    = new HashingPCMLine();
   private final AudioPlayer_JavaDesktop     player  = new AudioPlayer_JavaDesktop(locked, line);

   private InterimSession session = null;
   private double         millis  = 0;

   private void playUpToTheClock() {
      while (line.frames + AudioPlayer_JavaDesktop.BLOCK_FRAMES <= (long) (millis * FRAMES_PER_MILLI)) {
         player.playBlock();
      }
   }

   private void stepUntilCycle(final long cycle) {
      while (session.cycles() < cycle && !session.isHalted()) {
         session.step();
         millis += STEP_MILLIS;
         host.setNowMillis(millis);
         playUpToTheClock();
      }
   }

   private void type(final long cycle, final String text) {
      stepUntilCycle(cycle);
      session.input().paste(text);
   }

   @Test
   void theAudioDACOfMusicJsonPlaysTheSmalltalk72MusicSystemThroughTheLineOfTheWindowWithTheSamplesAndTheFramesOfTheCppHost() {
      session = XmsmallResources.sessionOf(XmsmallResources.committedRun("music"), host);
      session.connectAudioSink(samples);
      type(30000000, "12/18 1200\n");
      type(60000000, "@hh\n");
      type(200000000, "resume hh.sv2\n");
      type(420000000, "hh p");
      stepUntilCycle(LF_DOWN);
      session.input().pacer().keyDown(AltoKey.LF);
      stepUntilCycle(LF_UP);
      session.input().pacer().keyUp(AltoKey.LF);
      stepUntilCycle(CYCLES);
      assertFalse(session.isHalted(), session.haltReason());
      assertEquals(CPP_SAMPLES, samples.samples);
      assertEquals(Integer.toHexString(CPP_SAMPLES_HASH), Integer.toHexString(samples.hash));
      assertEquals(CPP_FRAMES, line.frames);
      assertEquals(CPP_SOUNDING, line.soundingFrames);
      assertEquals(Integer.toHexString(CPP_PCM_HASH), Integer.toHexString(line.hash));
   }

}
