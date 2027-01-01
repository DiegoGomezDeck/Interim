package com.consultar.interim.platform.running;

import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.host.session.InterimSession;
import com.consultar.interim.platform.files.DiskPackFile;
import com.consultar.interim.platform.files.TridentPackFile;
import com.consultar.interim.platform.files.TridentPackFiles;
import com.consultar.interim.platform.snapshots.MachineSnapshot;
import com.consultar.interim.shared.Run;
import com.consultar.interim.trident.TridentController;
import java.util.ArrayList;
import java.util.List;

public class RunPacks {

   private DiskPackFile     _pack0;
   private DiskPackFile     _pack1;
   private TridentPackFiles _tridentPacks;

   private RunPacks(final List<String> tridents) {
      _pack0        = null;
      _pack1        = null;
      _tridentPacks = new TridentPackFiles(tridents);
   }

   private static void load(InterimSession session, DiskUnit unit, DiskPackFile pack) {
      if (pack != null) {
         session.loadPack(unit, pack);
      }
   }

   private static void save(DiskUnit unit, DiskPackFile pack, MachineSnapshot snapshot) {
      if (pack != null) {
         snapshot.addPack(unit, pack);
      }
   }

   private void loadTridentPacksInto(InterimSession session) {
      for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
         if (_tridentPacks.pack(drive) != null) {
            session.loadTridentPack(drive, _tridentPacks.pack(drive));
         }
      }
   }

   public RunPacks(final Run run, final String restricted) {
      this(run.tridentsIn(restricted));
      if (run.hasDrive0()) {
         _pack0 = new DiskPackFile(run.drive0In(restricted));
      }
      if (run.hasDrive1()) {
         _pack1 = new DiskPackFile(run.drive1In(restricted));
      }
   }

   public RunPacks(final MachineSnapshot snapshot) {
      this(new ArrayList<>());
      _pack0 = snapshot.createPack(DiskUnit.DP0);
      _pack1 = snapshot.createPack(DiskUnit.DP1);
      for (int drive = 0; drive < TridentController.DRIVES; drive++) {
         _tridentPacks.add(snapshot.createTridentPack(drive));
      }
   }

   public void dispose() {
      if (_pack0 != null) {
         _pack0.dispose();
      }
      if (_pack1 != null) {
         _pack1.dispose();
      }
   }

   // public RunPacks(final RunPacks unused1) { /* no implementation */ }

   // public final RunPacks operator=(final RunPacks unused1) { /* no implementation */ }

   public final void loadInto(InterimSession session) {
      RunPacks.load(session, DiskUnit.DP0, _pack0);
      RunPacks.load(session, DiskUnit.DP1, _pack1);
      loadTridentPacksInto(session);
   }

   public final void change(DiskUnit unit, final String path, InterimSession session) {
      final DiskPackFile inserted = new DiskPackFile(path);
      final DiskPackFile removed  = pack(unit);
      RunPacks.load(session, unit, inserted);
      if (unit == DiskUnit.DP0) {
         _pack0 = inserted;
      }
      else {
         _pack1 = inserted;
      }
      if (removed != null) {
         removed.dispose();
      }
   }

   public final void saveIn(MachineSnapshot snapshot) {
      RunPacks.save(DiskUnit.DP0, _pack0, snapshot);
      RunPacks.save(DiskUnit.DP1, _pack1, snapshot);
      for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
         if (_tridentPacks.pack(drive) != null) {
            snapshot.addTridentPack(drive, _tridentPacks.pack(drive));
         }
      }
   }

   public final DiskPackFile pack(DiskUnit unit) {
      return unit == DiskUnit.DP0 ? _pack0 : _pack1;
   }

   public final TridentPackFile tridentPack(int drive) {
      return _tridentPacks.pack(drive);
   }

}
