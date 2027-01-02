package com.consultar.interim.host.panels;

import com.consultar.interim.shared.HostAddress;
import com.consultar.interim.shared.Run;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class InfoText {

   private static void addMarked(List<InfoLine> lines, InfoStyle style, final String text) {
      if (!text.isEmpty()) {
         lines.add(new InfoLine(style, MarkedText.runsOf(text)));
      }
   }

   private static void addMachine(List<InfoLine> lines, final Run run) {
      lines.add(InfoText.field("Model", InfoText.model(run)));
      for (final InfoLine device : InfoText.devices(run)) {
         lines.add(device);
      }
   }

   private static void addTridents(List<InfoLine> devices, final List<String> tridents) {
      for (int drive = 0; drive < tridents.size(); drive++) {
         if (!tridents.get(drive).isEmpty()) {
            devices.add(InfoText.field("Trident " + String.valueOf(drive), InfoText.packIn(tridents.get(drive))));
         }
      }
   }

   private static String present(boolean hasOne, final String one, boolean hasOther, final String other) {
      if (hasOne && hasOther) {
         return one + GlobalMembersInfoText.AND_ANOTHER + other;
      }
      if (hasOne) {
         return one;
      }
      return hasOther ? other : GlobalMembersInfoText.NONE;
   }

   private static InfoLine field(final String name, final String value) {
      return new InfoLine(InfoStyle.FIELD, new ArrayList<>(Arrays.asList(new MarkedRun(name, false), new MarkedRun(value, false))));
   }

   public static List<InfoLine> ofAltoOfARoom(final Run run) {
      ArrayList<InfoLine> lines = new ArrayList<>();
      InfoText.addMarked(lines, InfoStyle.DESCRIPTION, run.description());
      InfoText.addMarked(lines, InfoStyle.HELP, run.help());
      InfoText.addMachine(lines, run);
      return lines;
   }

   public static List<InfoLine> ofAltoWithoutItsHelp(final Run run) {
      ArrayList<InfoLine> lines = new ArrayList<>();
      InfoText.addMarked(lines, InfoStyle.DESCRIPTION, run.description());
      InfoText.addMachine(lines, run);
      return lines;
   }

   public static List<InfoLine> devices(final Run run) {
      ArrayList<InfoLine> devices = new ArrayList<>();
      devices.add(InfoText
            .field("Sound",
                   InfoText.present(run.playsAudioDAC(), GlobalMembersInfoText.AUDIO_DAC, run.hasLoudspeaker(), GlobalMembersInfoText.LOUDSPEAKER)));
      devices.add(InfoText
            .field("Printer",
                   InfoText.present(run.printsOnDover(), GlobalMembersInfoText.DOVER, run.printsOnHyType(), GlobalMembersInfoText.HYTYPE)));
      devices.add(InfoText.field("Ethernet", GlobalMembersInfoText.HOST_ADDRESS + HostAddress.textOf(run.hostAddress())));
      InfoText.addTridents(devices, run.tridents());
      return devices;
   }

   public static InfoLine snapshot(final String name) {
      return InfoText.field("Snapshot", name);
   }

   public static String model(final Run run) {
      return run.systemName() + ", " + run.controlRAM() + " control RAM";
   }

   public static String packIn(final String drive) {
      return drive.isEmpty() ? GlobalMembersInfoText.NONE : drive.substring(drive.lastIndexOf('/') + 1);
   }

   public static String off() {
      return "Off";
   }

   public static String running() {
      return "Running";
   }

   public static String halted() {
      return "Halted";
   }

   public static String halted(final String reason, long cycles) {
      return InfoText.halted() + " at cycle " + String.valueOf(cycles) + ": " + reason;
   }

   public void dispose() {
   }

}
