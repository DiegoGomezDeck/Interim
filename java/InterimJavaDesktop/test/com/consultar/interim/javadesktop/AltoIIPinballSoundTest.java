package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.function.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.host.audio.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.input.*;

class AltoIIPinballSoundTest {

   private static final double STEP_MILLIS      = 20;
   private static final int    FRAMES_PER_MILLI = LineAudioOutput_JavaDesktop.FRAMES_PER_SECOND / 1000;
   private static final long   TYPE_COMMAND     = 60000000;
   private static final long   PLAYED           = 167000000;
   private static final int    CPP_SAMPLES      = 1514;
   private static final int    CPP_SAMPLES_HASH = 0x18C53F10;
   private static final long   CPP_FRAMES       = 1928192;
   private static final long   CPP_SOUNDING     = 38743;
   private static final int    CPP_PCM_HASH     = 0x430C2AE5;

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

   private void stepUntil(final BooleanSupplier isTime) {
      while (!isTime.getAsBoolean() && !session.isHalted()) {
         session.step();
         millis += STEP_MILLIS;
         host.setNowMillis(millis);
         playUpToTheClock();
      }
   }

   private void stepUntilCycle(final long cycle) {
      stepUntil(() -> session.cycles() >= cycle);
   }

   private void press(final long typed, final long after, final AltoKey key, final long releasedAfter) {
      stepUntilCycle(typed + after);
      session.input().pacer().keyDown(key);
      stepUntilCycle(typed + releasedAfter);
      session.input().pacer().keyUp(key);
   }

   private void playTheFirstBalls(final String command) {
      stepUntilCycle(TYPE_COMMAND);
      session.input().paste(command + "\r");
      stepUntil(session.input()::isAtRest);
      final long typed = session.cycles();
      press(typed, 32000000, AltoKey.X, 33000000);
      press(typed, 52000000, AltoKey.TAB, 54000000);
      press(typed, 67000000, AltoKey.S, 80000000);
      press(typed, 102000000, AltoKey.S, 117000000);
      stepUntilCycle(typed + PLAYED);
   }

   @Test
   void theLoudspeakerOfGamesJsonSoundsThroughTheLineOfTheWindowWithTheSamplesAndTheFramesOfTheCppHostWhenPinballsBallHitsABumper() {
      session = XmsmallResources.sessionOf(XmsmallResources.committedRun("games"), host);
      session.connectAudioSink(samples);
      playTheFirstBalls("Pinball");
      assertFalse(session.isHalted(), session.haltReason());
      assertEquals(CPP_SAMPLES, samples.samples);
      assertEquals(Integer.toHexString(CPP_SAMPLES_HASH), Integer.toHexString(samples.hash));
      assertEquals(CPP_FRAMES, line.frames);
      assertEquals(CPP_SOUNDING, line.soundingFrames);
      assertEquals(Integer.toHexString(CPP_PCM_HASH), Integer.toHexString(line.hash));
   }

}
