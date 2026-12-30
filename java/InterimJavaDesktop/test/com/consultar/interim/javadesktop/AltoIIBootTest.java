package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.display.*;
import com.consultar.interim.host.screen.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.shared.*;
import com.consultar.interim.system.*;

class AltoIIBootTest {

   private static final int    CYCLES               = 60000000;
   private static final int    CPP_FRAME_HASH       = 0x10F28894;
   private static final int    CURSOR_SIDE          = 16;
   private static final int    CURSOR_PIXELS        = 51;
   private static final double CYCLES_PER_MEGACYCLE = 1e6;
   private static final double NANOS_PER_SECOND     = 1e9;
   private static final int    LONGEST_STEPS        = 204;
   private static final int    LONGEST_STEP_CYCLES  = 294000;

   private static int blackPixels(final FrameBuffer frame, final int width, final int height) {
      int black = 0;
      for (int y = 0; y < height; y++) {
         for (int x = 0; x < width; x++) {
            black += frame.isBlack(x, y) ? 1 : 0;
         }
      }
      return black;
   }

   private static void assertTheFrameTheCppAltoShows(final AltoScreen screen) {
      assertEquals(Integer.toHexString(CPP_FRAME_HASH), Integer.toHexString(FrameHash.of(screen)));
   }

   private static void assertBootsAsTheCppAlto(final InterimSession session, final InterimSessionHostSpy host) {
      for (int step = 0; step <= LONGEST_STEPS; step++) {
         host.setNowMillis(step * RealTimePacer.MAX_FRAME_MILLIS);
         session.step();
      }
      assertEquals((long) LONGEST_STEPS * LONGEST_STEP_CYCLES, session.cycles());
      while (session.cycles() < CYCLES) {
         session.cycle();
      }
      assertFalse(session.isHalted(), session.haltReason());
      assertTheFrameTheCppAltoShows(session.screen());
      assertEquals(LONGEST_STEPS + 1, host.shown.stream().filter("frame"::equals).count());
   }

   @Test
   void theXmsmallRunIsTheAltoIIXMWith1KOfControlRAMAndXmsmallInDP0OnlyThatTheCppAcceptanceTestBoots() {
      final Run run = XmsmallResources.xmsmallRun();
      assertEquals("Alto II XM", run.systemName());
      assertEquals("1K", run.controlRAM());
      assertEquals(AltoHardware.DEFAULT_HOST_ADDRESS, run.hostAddress());
      assertEquals("contralto2/Disks/xmsmall.dsk", run.drive0());
      assertFalse(run.hasDrive1());
      assertFalse(run.hasTridentBoard());
      assertFalse(run.printsOnDover());
      assertFalse(run.isOnUDPCable());
      assertFalse(run.hasSound());
      assertFalse(run.printsOnHyType());
      assertTrue(run.startsByItself());
   }

   @Test
   void theSessionOfTheXmsmallRunSteppedAsTheWindowStepsItAt50MillisecondsAFrameThenCycledTheRestShowsAfter60000000MicrocyclesTheFrameTheCppAltoShows() {
      final InterimSessionHostSpy host = new InterimSessionHostSpy();
      assertBootsAsTheCppAlto(XmsmallResources.xmsmallRunSession(host), host);
   }

   @Test
   void anInterimSessionSteppedAsTheWindowStepsItAt50MillisecondsAFrameThenCycledTheRestShowsAfter60000000MicrocyclesTheFrameTheCppAltoShows() {
      final InterimSessionHostSpy host = new InterimSessionHostSpy();
      assertBootsAsTheCppAlto(XmsmallResources.altoIIXMSessionWithXmsmallInDP0(host), host);
   }

   @Test
   void anInterimSessionCycledAsARoomCyclesItShowsAfter60000000MicrocyclesTheFrameTheCppAltoShows() {
      final InterimSessionHostSpy host    = new InterimSessionHostSpy();
      final InterimSession        session = XmsmallResources.altoIIXMSessionWithXmsmallInDP0(host);
      session.startFrame(0);
      for (int cycle = 0; cycle < CYCLES; cycle++) {
         session.cycle();
      }
      session.endFrame();
      assertFalse(session.isHalted(), session.haltReason());
      assertTheFrameTheCppAltoShows(session.screen());
      assertEquals(List.of("frame", "activity"), host.shown);
   }

   @Test
   void anAltoIIXMBootingXmsmallInDP0ShowsTheFrameTheCppAltoShowsAfter60000000Microcycles() {
      final Alto alto  = XmsmallResources.altoIIXMWithXmsmallInDP0();
      final long start = System.nanoTime();
      for (int cycle = 0; cycle < CYCLES; cycle++) {
         alto.machine().cycle();
      }
      final long nanos = System.nanoTime() - start;
      System.out.printf("xmsmall.dsk: %d microcycles at %.1f Mcycles/s%n", CYCLES, (CYCLES / CYCLES_PER_MEGACYCLE) / (nanos / NANOS_PER_SECOND));
      assertFalse(alto.isHalted(), alto.haltReason());
      assertEquals(Integer.toHexString(CPP_FRAME_HASH), Integer.toHexString(FrameHash.of(new FrameBufferScreen(alto.frameBuffer()))));
      assertTrue(alto.frameBuffer().isBlack(0, 0));
      assertEquals(CURSOR_PIXELS, blackPixels(alto.frameBuffer(), CURSOR_SIDE, CURSOR_SIDE));
      assertTrue(blackPixels(alto.frameBuffer(), FrameBuffer.WIDTH, FrameBuffer.HEIGHT) > CURSOR_PIXELS);
   }

}
