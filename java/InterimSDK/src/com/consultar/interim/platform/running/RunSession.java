package com.consultar.interim.platform.running;

import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.host.session.InterimSession;
import com.consultar.interim.host.session.InterimSessionHost;
import com.consultar.interim.host.session.RunAssembly;
import com.consultar.interim.host.session.SystemName;
import com.consultar.interim.platform.files.DiskPackFile;
import com.consultar.interim.platform.files.TridentPackFile;
import com.consultar.interim.platform.snapshots.KeptPROMs;
import com.consultar.interim.platform.snapshots.MachineHardware;
import com.consultar.interim.platform.snapshots.MachineSnapshot;
import com.consultar.interim.shared.Run;

public class RunSession {

   private final MachineHardware _hardware;
   private final KeptPROMs       _proms;
   private final RunPacks        _packs;
   private InterimSession        _session;

   private void fit(final Run run) {
      _packs.loadInto(_session);
      RunAssembly.plugDevicesOf(run, _session);
   }

   public RunSession(final Run run, PROMImages proms, final String restricted, InterimSessionHost host) {
      _hardware = new MachineHardware(run);
      _proms    = new KeptPROMs(SystemName.named(run.systemName()), proms);
      _packs    = new RunPacks(run, restricted);
      _session  = RunAssembly.sessionOf(run, _proms, host);
      fit(run);
      RunAssembly.startFromScratch(run, _session);
   }

   public RunSession(final Run run, PROMImages proms, final MachineSnapshot snapshot, InterimSessionHost host) {
      _hardware = new MachineHardware(run);
      _proms    = snapshot.promsOr(proms);
      _packs    = new RunPacks(snapshot);
      _session  = RunAssembly.sessionOf(run, _proms, host);
      fit(run);
      snapshot.restore(_session);
   }

   // public RunSession(final RunSession unused1) { /* no implementation */ }

   // public final RunSession operator=(final RunSession unused1) { /* no implementation */ }

   public final InterimSession session() {
      return _session;
   }

   public final DiskPackFile pack(DiskUnit unit) {
      return _packs.pack(unit);
   }

   public final TridentPackFile tridentPack(int drive) {
      return _packs.tridentPack(drive);
   }

   public final MachineSnapshot snapshot() {
      MachineSnapshot snapshot = new MachineSnapshot(_hardware, _session);
      _packs.saveIn(snapshot);
      snapshot.addPROMs(_proms);
      return snapshot;
   }

   public void dispose() {
   }

}
