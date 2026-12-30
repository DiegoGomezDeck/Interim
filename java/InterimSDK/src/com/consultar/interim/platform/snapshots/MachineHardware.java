package com.consultar.interim.platform.snapshots;

import com.consultar.interim.disk.PackGeometry;
import com.consultar.interim.host.session.RunAssembly;
import com.consultar.interim.host.session.TridentPackGeometry;
import com.consultar.interim.shared.HostAddress;
import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.system.AltoBoards;
import com.consultar.interim.trident.TridentController;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Objects;

public class MachineHardware {

   private static final int DIABLO_DRIVES  = 2;
   private static final int TRIDENT_DRIVES = TridentController.DRIVES;

   private String            _systemName;
   private String            _controlRAM;
   private int               _hostAddress;
   private AltoBoards        _boards;
   private ArrayList<String> _diabloPacks;
   private ArrayList<String> _tridentPacks;

   private static String diabloPackOf(final String image) {
      if (image.isEmpty()) {
         return GlobalMembersMachineHardware.NONE;
      }
      final boolean isDiablo44 = image.length() > GlobalMembersMachineHardware.DSK44.length()
            && image.startsWith(GlobalMembersMachineHardware.DSK44, image.length() - GlobalMembersMachineHardware.DSK44.length());
      return isDiablo44 ? GlobalMembersMachineHardware.DIABLO_44 : GlobalMembersMachineHardware.DIABLO_31;
   }

   private static String tridentPackOf(final String source) {
      if (source.isEmpty()) {
         return GlobalMembersMachineHardware.NONE;
      }
      return TridentPackGeometry.of(source).heads() == PackGeometry.T80.heads() ? GlobalMembersMachineHardware.T80
            : GlobalMembersMachineHardware.T300;
   }

   private static String packIn(final String drive, final String pack) {
      return "has " + (pack.isEmpty() ? "no" : "a " + pack) + " pack in " + drive;
   }

   private List<String> features() {
      ArrayList<String> features = new ArrayList<>(
            Arrays.asList("is an " + _systemName, "has " + _controlRAM + " of control RAM", "has host address " + hostAddress(),
                          _boards.hasTrident() ? "has a Trident board" : "has no Trident board",
                          _boards.hasOrbit() ? "has a Dover printer" : "has no Dover printer"));
      for (int drive = 0; drive < MachineHardware.DIABLO_DRIVES; drive++) {
         features.add(MachineHardware.packIn(GlobalMembersMachineHardware.DIABLO + String.valueOf(drive),
                                             _diabloPacks.get(SharedConversions.toIndex(drive))));
      }
      for (int drive = 0; drive < MachineHardware.TRIDENT_DRIVES; drive++) {
         features.add(MachineHardware.packIn(GlobalMembersMachineHardware.TRIDENT + String.valueOf(drive),
                                             _tridentPacks.get(SharedConversions.toIndex(drive))));
      }
      return features;
   }

   public MachineHardware(final Run run) {
      _systemName   = run.systemName();
      _controlRAM   = run.controlRAM();
      _hostAddress  = run.hostAddress();
      _boards       = RunAssembly.boardsOf(run);
      _diabloPacks  = new ArrayList<>(Arrays.asList(MachineHardware.diabloPackOf(run.drive0()), MachineHardware.diabloPackOf(run.drive1())));
      _tridentPacks = new ArrayList<>();
      for (int drive = 0; drive < SharedConversions.toIndex(MachineHardware.TRIDENT_DRIVES); drive++) {
         _tridentPacks
               .add(drive < run.tridents().size() ? MachineHardware.tridentPackOf(run.tridents().get(drive)) : GlobalMembersMachineHardware.NONE);
      }
   }

   public MachineHardware(SnapshotReader reader) {
      _systemName   = reader.readText("system", GlobalMembersMachineHardware.NONE);
      _controlRAM   = reader.readText("control RAM", GlobalMembersMachineHardware.NONE);
      _hostAddress  = reader.readInt("host address", 0);
      _boards       = new AltoBoards(reader.readBool("Trident board", false), reader.readBool("Dover", false));
      _diabloPacks  = new ArrayList<>();
      _tridentPacks = new ArrayList<>();
      for (int drive = 0; drive < MachineHardware.DIABLO_DRIVES; drive++) {
         _diabloPacks.add(reader.readText(GlobalMembersMachineHardware.DIABLO + String.valueOf(drive), GlobalMembersMachineHardware.NONE));
      }
      for (int drive = 0; drive < MachineHardware.TRIDENT_DRIVES; drive++) {
         _tridentPacks.add(reader.readText(GlobalMembersMachineHardware.TRIDENT + String.valueOf(drive), GlobalMembersMachineHardware.NONE));
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeText("system", _systemName);
      writer.writeText("control RAM", _controlRAM);
      writer.writeInt("host address", _hostAddress);
      writer.writeBool("Trident board", _boards.hasTrident());
      writer.writeBool("Dover", _boards.hasOrbit());
      for (int drive = 0; drive < MachineHardware.DIABLO_DRIVES; drive++) {
         writer.writeText(GlobalMembersMachineHardware.DIABLO + String.valueOf(drive), _diabloPacks.get(SharedConversions.toIndex(drive)));
      }
      for (int drive = 0; drive < MachineHardware.TRIDENT_DRIVES; drive++) {
         writer.writeText(GlobalMembersMachineHardware.TRIDENT + String.valueOf(drive), _tridentPacks.get(SharedConversions.toIndex(drive)));
      }
   }

   public final String systemName() {
      return _systemName;
   }

   public final String hostAddress() {
      return HostAddress.textOf(_hostAddress);
   }

   public final PackGeometry tridentGeometry(int drive) {
      return Objects.equals(_tridentPacks.get(SharedConversions.toIndex(drive)), GlobalMembersMachineHardware.T80) ? PackGeometry.T80
            : PackGeometry.T300;
   }

   public final String differenceFrom(final MachineHardware room) {
      final List<String> own    = features();
      final List<String> others = room.features();
      for (int feature = 0; feature < own.size(); feature++) {
         if (!Objects.equals(own.get(feature), others.get(feature))) {
            return own.get(feature) + ", and the room's " + others.get(feature);
         }
      }
      return "";
   }

   public void dispose() {
   }

}
