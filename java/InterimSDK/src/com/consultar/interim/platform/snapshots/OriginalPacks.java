package com.consultar.interim.platform.snapshots;

import com.consultar.interim.disk.DiskUnit;
import com.consultar.interim.platform.files.DiskPackFile;
import com.consultar.interim.platform.files.LocalResourceFiles;
import com.consultar.interim.platform.files.PackImage;
import com.consultar.interim.platform.files.TridentPackFiles;
import com.consultar.interim.shared.BlankTridentPack;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class OriginalPacks {

   private final String _restricted;

   private static String fileOf(final Run run, DiskUnit unit) {
      return unit == DiskUnit.DP0 ? run.drive0() : run.drive1();
   }

   private static boolean isHere(final String source) {
      return BlankTridentPack.isNamed(source) || new LocalResourceFiles().exists(source);
   }

   private static String nameOf(final String source) {
      return source.substring(source.lastIndexOf("/") + 1);
   }

   private static void requireHere(final String source) {
      if (!OriginalPacks.isHere(source)) {
         throw new IllegalStateException("the disk " + OriginalPacks.nameOf(source) + " is not here, and this snapshot does not carry it whole");
      }
   }

   private static void change(PackImage original, final PackChanges changes, final String source) {
      if (!changes.areOf(original)) {
         throw new IllegalStateException("the disk " + OriginalPacks.nameOf(source) + " here is not the one this snapshot was saved with");
      }
      changes.applyTo(original);
   }

   private String sourceOf(final Run run, DiskUnit unit) {
      return unit == DiskUnit.DP0 ? run.drive0In(_restricted) : run.drive1In(_restricted);
   }

   private void takeOutOf(MachineSnapshot machine, final Run run) {
      for (final DiskUnit unit : GlobalMembersOriginalPacks.UNITS) {
         if (!OriginalPacks.fileOf(run, unit).isEmpty() && OriginalPacks.isHere(sourceOf(run, unit))) {
            machine.keepOnlyChangesOf(unit, new DiskPackFile(sourceOf(run, unit)));
         }
      }
      final List<String> tridents = run.tridentsIn(_restricted);
      for (int drive = 0; drive < SharedConversions.toInt(tridents.size()); drive++) {
         if (!tridents.get(SharedConversions.toIndex(drive)).isEmpty() && OriginalPacks.isHere(tridents.get(SharedConversions.toIndex(drive)))) {
            machine.keepOnlyChangesOfTrident(drive,
                                             new TridentPackFiles(new ArrayList<>(Arrays.asList(tridents.get(SharedConversions.toIndex(drive)))))
                                                   .pack(0));
         }
      }
   }

   private void putBackIn(MachineSnapshot machine, final Run run) {
      for (final DiskUnit unit : GlobalMembersOriginalPacks.UNITS) {
         if (machine.hasChangesOf(unit)) {
            OriginalPacks.requireHere(sourceOf(run, unit));
            DiskPackFile pack = new DiskPackFile(sourceOf(run, unit));
            OriginalPacks.change(pack, machine.changesOf(unit), sourceOf(run, unit));
            machine.addPack(unit, pack);
         }
      }
      final List<String> tridents = run.tridentsIn(_restricted);
      for (int drive = 0; drive < SharedConversions.toInt(tridents.size()); drive++) {
         if (machine.hasChangesOfTrident(drive)) {
            OriginalPacks.requireHere(tridents.get(SharedConversions.toIndex(drive)));
            final TridentPackFiles packs = new TridentPackFiles(new ArrayList<>(Arrays.asList(tridents.get(SharedConversions.toIndex(drive)))));
            OriginalPacks.change(packs.pack(0), machine.changesOfTrident(drive), tridents.get(SharedConversions.toIndex(drive)));
            machine.addTridentPack(drive, packs.pack(0));
         }
      }
   }

   public OriginalPacks(final String restricted) {
      _restricted = restricted;
   }

   public static List<String> neededBy(final RoomSnapshot snapshot, final Room room) {
      final List<MachineSnapshot> machines = snapshot.machinesFor(room);
      ArrayList<String>           needed   = new ArrayList<>();
      for (int machine = 0; machine < room.size(); machine++) {
         final Run             run   = room.machine(machine).run();
         final MachineSnapshot saved = machines.get(SharedConversions.toIndex(machine));
         for (final DiskUnit unit : GlobalMembersOriginalPacks.UNITS) {
            if (saved.hasChangesOf(unit)) {
               needed.add(OriginalPacks.fileOf(run, unit));
            }
         }
         for (int drive = 0; drive < SharedConversions.toInt(run.tridents().size()); drive++) {
            if (saved.hasChangesOfTrident(drive) && !BlankTridentPack.isNamed(run.tridents().get(SharedConversions.toIndex(drive)))) {
               needed.add(run.tridents().get(SharedConversions.toIndex(drive)));
            }
         }
      }
      return needed;
   }

   public final RoomSnapshot takenOutOf(final RoomSnapshot snapshot, final Room room) {
      ArrayList<MachineSnapshot> machines = new ArrayList<>();
      for (final MachineSnapshot saved : snapshot.machinesFor(room)) {
         MachineSnapshot machine = new MachineSnapshot(saved);
         takeOutOf(machine, room.machine(SharedConversions.toInt(machines.size())).run());
         machines.add(new MachineSnapshot(machine));
      }
      return snapshot.withMachines(machines);
   }

   public final RoomSnapshot putBackIn(final RoomSnapshot snapshot, final Room today) {
      final Room                 room     = snapshot.roomOr(today);
      ArrayList<MachineSnapshot> machines = new ArrayList<>();
      for (final MachineSnapshot saved : snapshot.machinesFor(room)) {
         MachineSnapshot machine = new MachineSnapshot(saved);
         putBackIn(machine, room.machine(SharedConversions.toInt(machines.size())).run());
         machines.add(new MachineSnapshot(machine));
      }
      return snapshot.withMachines(machines);
   }

   public void dispose() {
   }

}
