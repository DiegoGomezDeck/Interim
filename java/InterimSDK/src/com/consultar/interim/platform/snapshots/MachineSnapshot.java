package com.consultar.interim.platform.snapshots;

import com.consultar.interim.cpu.PROMImages;
import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.display.FrameBuffer;
import com.consultar.interim.dover.PrintedPage;
import com.consultar.interim.host.session.InterimSession;
import com.consultar.interim.host.session.PrintTray;
import com.consultar.interim.host.session.SystemName;
import com.consultar.interim.platform.files.Deflater;
import com.consultar.interim.platform.files.DiskPackFile;
import com.consultar.interim.platform.files.Inflater;
import com.consultar.interim.platform.files.TridentPackFile;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import java.util.List;

public class MachineSnapshot {

   private NamedBlocks     _blocks;
   private MachineHardware _hardware;

   private static List<Byte> savedBy(final MachineHardware hardware) {
      final CompressedSnapshot saved  = new CompressedSnapshot();
      SnapshotWriter           writer = new SnapshotWriter(saved.snapshot());
      hardware.saveTo(writer);
      return saved.bytes();
   }

   private static List<Byte> savedBy(final InterimSession session) {
      final CompressedSnapshot saved  = new CompressedSnapshot();
      SnapshotWriter           writer = new SnapshotWriter(saved.snapshot());
      session.saveTo(writer);
      return saved.bytes();
   }

   private static List<Byte> savedBy(final PrintedPage sheet) {
      final CompressedSnapshot saved  = new CompressedSnapshot();
      SnapshotWriter           writer = new SnapshotWriter(saved.snapshot());
      sheet.saveTo(writer);
      return saved.bytes();
   }

   private static MachineHardware hardwareIn(final NamedBlocks blocks) {
      final CompressedSnapshot saved  = new CompressedSnapshot(blocks.at(GlobalMembersMachineSnapshot.HARDWARE));
      SnapshotReader           reader = new SnapshotReader(saved.snapshot());
      return new MachineHardware(reader);
   }

   private static String nameOf(DiskUnit unit) {
      return unit == DiskUnit.DP0 ? "drive 0" : "drive 1";
   }

   private static String nameOfTrident(int drive) {
      return "Trident drive " + String.valueOf(drive);
   }

   private static String changesOf(final String pack) {
      return pack + " changes";
   }

   private static String nameOfSheet(int page) {
      return "printed sheet " + String.valueOf(page + 1);
   }

   private void addSheets(final PrintTray tray) {
      for (int page = 0; page < tray.pages(); page++) {
         _blocks.add(MachineSnapshot.nameOfSheet(page), MachineSnapshot.savedBy(tray.page(page)));
      }
   }

   private void putBackSheets(InterimSession session) {
      for (int page = 0; _blocks.has(MachineSnapshot.nameOfSheet(page)); page++) {
         MachineSnapshot.putBackSheet(_blocks.at(MachineSnapshot.nameOfSheet(page)), session);
      }
   }

   private static void putBackSheet(final List<Byte> compressed, InterimSession session) {
      final CompressedSnapshot saved  = new CompressedSnapshot(compressed);
      SnapshotReader           reader = new SnapshotReader(saved.snapshot());
      PrintedPage              sheet  = new PrintedPage();
      sheet.restoreFrom(reader);
      session.putBackInPrintTray(sheet);
      if (sheet != null) {
         sheet.dispose();
      }
   }

   private void addChanges(final String pack, final PackChanges changes) {
      _blocks.remove(pack);
      _blocks.add(MachineSnapshot.changesOf(pack), Deflater.compressed(changes.bytes()));
   }

   private PackChanges changesIn(final String pack) {
      return new PackChanges(Inflater.inflated(_blocks.at(MachineSnapshot.changesOf(pack))));
   }

   public MachineSnapshot(final MachineHardware hardware, final InterimSession session) {
      _blocks   = new NamedBlocks();
      _hardware = hardware;
      _blocks.add(GlobalMembersMachineSnapshot.HARDWARE, MachineSnapshot.savedBy(hardware));
      _blocks.add(GlobalMembersMachineSnapshot.STATE, MachineSnapshot.savedBy(session));
      addSheets(session.printTray());
   }

   public MachineSnapshot(final MachineSnapshot that) {
      _blocks   = new NamedBlocks(that._blocks);
      _hardware = that._hardware;
   }

   public MachineSnapshot(final List<Byte> bytes) {
      _blocks   = new NamedBlocks(bytes);
      _hardware = MachineSnapshot.hardwareIn(_blocks);
   }

   public final void addPack(DiskUnit unit, final DiskPackFile pack) {
      _blocks.remove(MachineSnapshot.changesOf(MachineSnapshot.nameOf(unit)));
      _blocks.add(MachineSnapshot.nameOf(unit), Deflater.compressed(pack.bytes()));
   }

   public final void addTridentPack(int drive, final TridentPackFile pack) {
      Deflater image = new Deflater();
      pack.addTo(image);
      _blocks.remove(MachineSnapshot.changesOf(MachineSnapshot.nameOfTrident(drive)));
      _blocks.add(MachineSnapshot.nameOfTrident(drive), image.finish());
   }

   public final void keepOnlyChangesOf(DiskUnit unit, final DiskPackFile original) {
      DiskPackFile whole = createPack(unit);
      if (whole != null && whole.geometry().sectorCount() == original.geometry().sectorCount()) {
         addChanges(MachineSnapshot.nameOf(unit), new PackChanges(original, whole));
      }
      if (whole != null) {
         whole.dispose();
      }
   }

   public final void keepOnlyChangesOfTrident(int drive, final TridentPackFile original) {
      TridentPackFile whole = createTridentPack(drive);
      if (whole != null && whole.geometry().sectorCount() == original.geometry().sectorCount()) {
         addChanges(MachineSnapshot.nameOfTrident(drive), new PackChanges(original, whole));
      }
      if (whole != null) {
         whole.dispose();
      }
   }

   public final boolean hasChangesOf(DiskUnit unit) {
      return _blocks.has(MachineSnapshot.changesOf(MachineSnapshot.nameOf(unit)));
   }

   public final boolean hasChangesOfTrident(int drive) {
      return _blocks.has(MachineSnapshot.changesOf(MachineSnapshot.nameOfTrident(drive)));
   }

   public final PackChanges changesOf(DiskUnit unit) {
      return changesIn(MachineSnapshot.nameOf(unit));
   }

   public final PackChanges changesOfTrident(int drive) {
      return changesIn(MachineSnapshot.nameOfTrident(drive));
   }

   public final void addPROMs(final KeptPROMs proms) {
      _blocks.add(GlobalMembersMachineSnapshot.PROMS, Deflater.compressed(proms.bytes()));
   }

   public final void removePROMs() {
      _blocks.remove(GlobalMembersMachineSnapshot.PROMS);
   }

   public final boolean hasPROMs() {
      return _blocks.has(GlobalMembersMachineSnapshot.PROMS);
   }

   public final KeptPROMs promsOr(final PROMImages installed) {
      if (hasPROMs()) {
         return new KeptPROMs(Inflater.inflated(_blocks.at(GlobalMembersMachineSnapshot.PROMS)));
      }
      try {
         return new KeptPROMs(SystemName.named(_hardware.systemName()), installed);
      }
      catch (final RuntimeException ignored1) {
         throw new IllegalStateException("the ROMs of the " + _hardware.systemName() + " are not here, and this snapshot does not carry them");
      }
   }

   public final MachineHardware hardware() {
      return _hardware;
   }

   public final boolean hasPack(DiskUnit unit) {
      return _blocks.has(MachineSnapshot.nameOf(unit));
   }

   public final boolean hasTridentPack(int drive) {
      return _blocks.has(MachineSnapshot.nameOfTrident(drive));
   }

   public final DiskPackFile createPack(DiskUnit unit) {
      if (!hasPack(unit)) {
         return null;
      }
      return new DiskPackFile(Inflater.inflated(_blocks.at(MachineSnapshot.nameOf(unit))));
   }

   public final TridentPackFile createTridentPack(int drive) {
      if (!hasTridentPack(drive)) {
         return null;
      }
      final String name  = MachineSnapshot.nameOfTrident(drive);
      Inflater     image = new Inflater(_blocks.at(name));
      return new TridentPackFile(_hardware.tridentGeometry(drive), image, name);
   }

   public final void restoreScreen(FrameBuffer screen) {
      final CompressedSnapshot state  = new CompressedSnapshot(_blocks.at(GlobalMembersMachineSnapshot.STATE));
      SnapshotReader           reader = new SnapshotReader(state.snapshot());
      reader.openSection(GlobalMembersMachineSnapshot.DISPLAY);
      reader.openSection(GlobalMembersMachineSnapshot.FRAME_BUFFER);
      screen.restoreFrom(reader);
   }

   public final void restore(InterimSession session) {
      final CompressedSnapshot state  = new CompressedSnapshot(_blocks.at(GlobalMembersMachineSnapshot.STATE));
      SnapshotReader           reader = new SnapshotReader(state.snapshot());
      session.restoreFrom(reader);
      putBackSheets(session);
   }

   public final List<Byte> bytes() {
      return _blocks.bytes();
   }

   public void dispose() {
   }

}
