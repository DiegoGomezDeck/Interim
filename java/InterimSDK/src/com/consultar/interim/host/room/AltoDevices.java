package com.consultar.interim.host.room;

import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class AltoDevices {

   private static boolean endsWith(final String model, final String pack) {
      return pack.length() >= model.length() && pack.startsWith(model, pack.length() - model.length());
   }

   private static String nameOf(final String pack) {
      final String file = pack.substring(pack.lastIndexOf('/') + 1);
      return file.substring(0, 0 + file.lastIndexOf('.'));
   }

   private static AltoDevice diabloWith(final String pack, DeviceKind kind) {
      return new AltoDevice(kind, AltoDevices.endsWith(GlobalMembersAltoDevices.DIABLO_44, pack) ? "Diablo 44" : "Diablo 31", 0,
            AltoDevices.nameOf(pack));
   }

   private static AltoDevice tridentWith(final String pack, int drive) {
      return AltoDevices.endsWith(GlobalMembersAltoDevices.T300, pack)
            ? new AltoDevice(DeviceKind.TRIDENT_T300, "Trident T-300", drive, AltoDevices.nameOf(pack))
            : new AltoDevice(DeviceKind.TRIDENT_T80, "Trident T-80", drive, AltoDevices.nameOf(pack));
   }

   public static List<AltoDevice> of(final Run run) {
      ArrayList<AltoDevice> devices = new ArrayList<>();
      if (run.playsAudioDAC()) {
         devices.add(new AltoDevice(DeviceKind.AUDIO_DAC, "Audio DAC"));
      }
      if (run.hasLoudspeaker()) {
         devices.add(new AltoDevice(DeviceKind.LOUDSPEAKER, "Loudspeaker"));
      }
      if (run.printsOnDover()) {
         devices.add(new AltoDevice(DeviceKind.DOVER, "Dover"));
      }
      if (run.printsOnHyType()) {
         devices.add(new AltoDevice(DeviceKind.HYTYPE, "HyType"));
      }
      if (run.hasDrive0()) {
         devices.add(AltoDevices.diabloWith(run.drive0(), DeviceKind.FIRST_DIABLO));
      }
      if (run.hasDrive1()) {
         devices.add(AltoDevices.diabloWith(run.drive1(), DeviceKind.SECOND_DIABLO));
      }
      final List<String> tridents = run.tridents();
      for (int drive = 0; drive < tridents.size(); drive++) {
         if (!tridents.get(drive).isEmpty()) {
            devices.add(AltoDevices.tridentWith(tridents.get(drive), SharedConversions.toInt(drive)));
         }
      }
      return devices;
   }

   public void dispose() {
   }

}
