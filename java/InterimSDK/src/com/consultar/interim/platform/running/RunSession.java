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

   private final Run       _run;
   private String          _drive0;
   private String          _drive1;
   private final KeptPROMs _proms;
   private RunPacks        _packs;
   private InterimSession  _session;

   private void fit(final Run run) {
      _packs.loadInto(_session);
      RunAssembly.plugDevicesOf(run, _session);
      RunAssembly.holdBootKeysOf(run, _session);
   }

   public RunSession(final Run run, PROMImages proms, final String restricted, InterimSessionHost host) {
      _run     = run;
      _drive0  = run.drive0();
      _drive1  = run.drive1();
      _proms   = new KeptPROMs(SystemName.named(run.systemName()), proms);
      _packs   = new RunPacks(run, restricted);
      _session = RunAssembly.sessionOf(run, _proms, host);
      fit(run);
      RunAssembly.startFromScratch(run, _session);
   }

   public RunSession(final Run run, PROMImages proms, final MachineSnapshot snapshot, InterimSessionHost host) {
      _run     = run;
      _drive0  = run.drive0();
      _drive1  = run.drive1();
      _proms   = snapshot.promsOr(proms);
      _packs   = new RunPacks(snapshot);
      _session = RunAssembly.sessionOf(run, _proms, host);
      fit(run);
      snapshot.restore(_session);
   }

   // public RunSession(final RunSession unused1) { /* no implementation */ }

   // public final RunSession operator=(final RunSession unused1) { /* no implementation */ }

   public final InterimSession session() {
      return _session;
   }

   public final void changePack(DiskUnit unit, final String path) {
      _packs.change(unit, path, _session);
      if (unit == DiskUnit.DP0) {
         _drive0 = path;
      }
      else {
         _drive1 = path;
      }
   }

   public final DiskPackFile pack(DiskUnit unit) {
      return _packs.pack(unit);
   }

   public final TridentPackFile tridentPack(int drive) {
      return _packs.tridentPack(drive);
   }

   public final MachineSnapshot snapshot() {
      MachineSnapshot snapshot = new MachineSnapshot(new MachineHardware(_run.withPacks(_drive0, _drive1)), _session);
      _packs.saveIn(snapshot);
      snapshot.addPROMs(_proms);
      return snapshot;
   }

   public void dispose() {
   }

}
