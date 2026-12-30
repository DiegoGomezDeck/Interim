package com.consultar.interim.javadesktop;

import static org.junit.jupiter.api.Assumptions.*;

import java.nio.file.*;
import java.util.stream.*;
import com.consultar.interim.disk.*;
import com.consultar.interim.host.session.*;
import com.consultar.interim.platform.files.*;
import com.consultar.interim.platform.running.*;
import com.consultar.interim.shared.*;
import com.consultar.interim.system.*;

class XmsmallResources {

   static final Path           ALL        = Paths.get(System.getProperty("interim.resources", "../../resources"));
   static final Path           RESTRICTED = ALL.resolve("restricted");
   private static final Path   RUNS       = ALL.resolve("runs");
   private static final Path   RESOURCES  = RESTRICTED.resolve("contralto2");
   static final Path           ROM        = RESOURCES.resolve("ROM");
   private static final Path   XMSMALL    = RESOURCES.resolve("Disks").resolve("xmsmall.dsk");
   private static final String ALTO_II_XM = "{\"drive0\": null, \"system\": \"Alto II XM\", \"controlRAM\": \"1K\"}";

   private static AltoSystem altoIIXM() {
      return SystemName.named("Alto II XM");
   }

   private static boolean present(final AltoSystem system, final String prom) {
      return Files.isRegularFile(ROM.resolve(system.promFolder()).resolve(prom)) || Files.isRegularFile(ROM.resolve(prom));
   }

   private static boolean present() {
      final AltoSystem system = altoIIXM();
      return IntStream.range(0, system.proms()).allMatch(index -> present(system, system.prom(index))) && present(system, system.dispatchPROMChip().prom()) && Files.isRegularFile(XMSMALL);
   }

   static void assumePresent() {
      assumeTrue(present(), "no PROMs or xmsmall.dsk in " + RESOURCES + ": run ./fetch-resources.sh xmsmall");
   }

   private static InterimSession sessionFor(final Run run, final InterimSessionHost host) {
      return new RunSession(run, InstalledPROMs.withContrAlto2sIn(ALL.toString(), RESTRICTED.toString()).of(run), RESTRICTED.toString(), host).session();
   }

   static Alto altoIIXMWithXmsmallInDP0() {
      assumePresent();
      final AltoSystem system = altoIIXM();
      final Alto       alto   = new Alto(new ROMFolderPROMs(ROM.toString(), system.promFolder()), system, ControlRAMSize.named("1K"), AltoHardware.DEFAULT_HOST_ADDRESS, AltoBoards.none());
      alto.loadPack(DiskUnit.DP0, xmsmall());
      return alto;
   }

   static InterimSession altoIIXMSession(final InterimSessionHost host) {
      assumePresent();
      return sessionFor(RunJSON.read("altoIIXM.json", ALTO_II_XM), host);
   }

   static InterimSession altoIIXMSessionWithXmsmallInDP0(final InterimSessionHost host) {
      final InterimSession session = altoIIXMSession(host);
      session.loadPack(DiskUnit.DP0, xmsmall());
      return session;
   }

   static Run committedRun(final String name) {
      return new RunNames_JavaDesktop(new RunFolderFiles_JavaDesktop(RUNS.toString())).run(name);
   }

   static Run xmsmallRun() {
      return committedRun("xmsmall");
   }

   static InterimSession sessionOf(final Run run, final InterimSessionHost host) {
      final AltoSystem system = SystemName.named(run.systemName());
      assumeTrue(IntStream.range(0, system.proms()).allMatch(index -> present(system, system.prom(index))) && present(system, system.dispatchPROMChip().prom()) && Files.isRegularFile(RESTRICTED.resolve(run.drive0())), "no PROMs or " + run.drive0() + " in " + RESTRICTED + ": run ./fetch-resources.sh");
      return sessionFor(run, host);
   }

   static RunArgument_JavaDesktop committedRoom(final String name) {
      final RunArgument_JavaDesktop argument = RunArgument_JavaDesktop.of(name, ALL.toString());
      assumePresent();
      assumeTrue(argument.room().missingPacksIn(argument.restricted(), new LocalResourceFiles()).isEmpty(), "no packs of the room " + name + " in " + RESTRICTED + ": run ./fetch-resources.sh");
      return argument;
   }

   static InterimSession xmsmallRunSession(final InterimSessionHost host) {
      assumePresent();
      return sessionFor(xmsmallRun(), host);
   }

   static DiskPackFile xmsmall() {
      assumePresent();
      return new DiskPackFile(XMSMALL.toString());
   }

}
