package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assertions.*;

import java.util.*;
import org.junit.jupiter.api.*;
import com.consultar.interim.platform.files.*;
import com.consultar.interim.platform.running.*;
import com.consultar.interim.shared.*;
import com.consultar.interim.system.*;

class RunSessionTest {

   private static final String XMSMALL = "\"contralto2/Disks/xmsmall.dsk\"";

   private final InterimSessionHostSpy host = new InterimSessionHostSpy();

   private RunSession sessionOf(final String json) {
      XmsmallResources.assumePresent();
      final AltoSystem system = new AltoIIXMSystem();
      return new RunSession(RunJSON.read("test.json", json), new ROMFolderPROMs(XmsmallResources.ROM.toString(), system.promFolder()), XmsmallResources.RESTRICTED.toString(), host);
   }

   private void showOneFrameOf(final RunSession run) {
      run.session().startFrame(0);
      run.session().endFrame();
   }

   @Test
   void theSessionOfARunHasThePackOfItsDrive0InDP0AndThePackOfItsDrive1InDP1() {
      final RunSession run = sessionOf("{\"drive0\": " + XMSMALL + ", \"drive1\": " + XMSMALL + "}");
      showOneFrameOf(run);
      assertEquals(List.of(true), host.drive0Loaded);
      assertEquals(List.of(true), host.drive1Loaded);
   }

   @Test
   void aRunWithNoDrive1LeavesDP1Empty() {
      final RunSession run = sessionOf("{\"drive0\": " + XMSMALL + ", \"drive1\": null}");
      showOneFrameOf(run);
      assertEquals(List.of(true), host.drive0Loaded);
      assertEquals(List.of(false), host.drive1Loaded);
   }

   @Test
   void aRunThatWaitsForItsPowerButtonStartsOff() {
      assertTrue(sessionOf("{\"drive0\": " + XMSMALL + ", \"power\": \"button\"}").session().isOff());
   }

   @Test
   void aRunThatStartsByItselfStartsOn() {
      assertFalse(sessionOf("{\"drive0\": " + XMSMALL + ", \"power\": \"auto\"}").session().isOff());
   }

   @Test
   void theSessionOfARunHasTheBlankTridentPackOfItsTrident0InTridentDrive0() {
      final RunSession run = sessionOf("{\"drive0\": " + XMSMALL + ", \"trident0\": \"blank T-80\"}");
      showOneFrameOf(run);
      assertEquals(List.of(true), host.trident0Loaded);
      assertEquals(List.of(false), host.trident1Loaded);
   }

   @Test
   void theTridentPackOfARunIsOpenedInTheRestrictedFolder() {
      XmsmallResources.assumePresent();
      final RuntimeException error = assertThrows(RuntimeException.class, () -> sessionOf("{\"drive0\": " + XMSMALL + ", \"trident0\": \"tridents/missing.dsk300\"}"));
      assertEquals("no Trident pack image file " + XmsmallResources.RESTRICTED.resolve("tridents/missing.dsk300"), error.getMessage());
   }

}
