package com.consultar.interim.host.session;

import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.disk.PackGeometry;
import com.consultar.interim.input.AltoKey;
import com.consultar.interim.shared.BlankTridentPack;
import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.system.AltoBoards;
import java.util.ArrayList;
import java.util.List;

public class RunAssembly {

   private static DiskPack tridentPackOf(final String source, PackOpener packs) {
      final PackGeometry geometry = TridentPackGeometry.of(source);
      return BlankTridentPack.isNamed(source) ? packs.blankTridentPack(geometry) : packs.tridentPack(source, geometry);
   }

   public static AltoBoards boardsOf(final Run run) {
      return new AltoBoards(run.hasTridentBoard(), run.printsOnDover());
   }

   public static InterimSession sessionOf(final Run run, PROMImages proms, InterimSessionHost host) {
      return new InterimSession(proms, SystemName.named(run.systemName()), ControlRAMSize.named(run.controlRAM()), run.hostAddress(),
            RunAssembly.boardsOf(run), host);
   }

   public static void loadPacksOf(final Run run, final String restricted, PackOpener packs, InterimSession session) {
      if (run.hasDrive0()) {
         session.loadPack(DiskUnit.DP0, packs.diabloPack(run.drive0In(restricted)));
      }
      if (run.hasDrive1()) {
         session.loadPack(DiskUnit.DP1, packs.diabloPack(run.drive1In(restricted)));
      }
      final List<String> tridents = run.tridentsIn(restricted);
      for (int drive = 0; drive < SharedConversions.toInt(tridents.size()); drive++) {
         final String source = tridents.get(SharedConversions.toIndex(drive));
         if (!source.isEmpty()) {
            session.loadTridentPack(drive, RunAssembly.tridentPackOf(source, packs));
         }
      }
   }

   public static void plugDevicesOf(final Run run, InterimSession session) {
      if (run.playsAudioDAC()) {
         session.plugAudioDAC();
      }
      if (run.hasLoudspeaker()) {
         session.plugLoudspeaker();
      }
      if (run.printsOnHyType()) {
         session.plugHyTypePrinter();
      }
   }

   public static void holdBootKeysOf(final Run run, InterimSession session) {
      ArrayList<AltoKey> keys = new ArrayList<>();
      for (final String name : run.bootKeys()) {
         keys.add(BootKeyName.named(name));
      }
      session.holdBootKeys(keys);
   }

   public static void startFromScratch(final Run run, InterimSession session) {
      if (!run.startsByItself()) {
         session.powerOff();
      }
   }

   public void dispose() {
   }

}
