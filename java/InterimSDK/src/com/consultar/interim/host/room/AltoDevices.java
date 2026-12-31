package com.consultar.interim.host.room;

import com.consultar.interim.shared.Run;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class AltoDevices {

   private static AltoDevice tridentWith(final String pack, int drive) {
      final boolean isT300 = pack.length() >= GlobalMembersAltoDevices.T300.length()
            && pack.startsWith(GlobalMembersAltoDevices.T300, pack.length() - GlobalMembersAltoDevices.T300.length());
      return isT300 ? new AltoDevice(DeviceKind.TRIDENT_T300, "Trident T-300", drive) : new AltoDevice(DeviceKind.TRIDENT_T80, "Trident T-80", drive);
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
      if (run.hasDrive1()) {
         devices.add(new AltoDevice(DeviceKind.SECOND_DIABLO, "Second Diablo"));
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
