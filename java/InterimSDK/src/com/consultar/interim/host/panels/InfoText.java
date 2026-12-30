package com.consultar.interim.host.panels;

import com.consultar.interim.host.credits.Origin;
import com.consultar.interim.host.credits.Origins;
import com.consultar.interim.shared.HostAddress;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.Run;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class InfoText {

   private static InfoLine plain(InfoStyle style, final String text) {
      return new InfoLine(style, new ArrayList<>(Arrays.asList(new MarkedRun(text, false))));
   }

   private static void addMarked(List<InfoLine> lines, InfoStyle style, final String text) {
      if (!text.isEmpty()) {
         lines.add(new InfoLine(style, MarkedText.runsOf(text)));
      }
   }

   private static void addCredit(List<InfoLine> lines, final String credit) {
      if (!credit.isEmpty()) {
         lines.add(InfoText.plain(InfoStyle.HEADING, "Background"));
         lines.add(InfoText.plain(InfoStyle.TEXT, credit));
      }
   }

   private static void addOrigins(List<InfoLine> lines, final List<Origin> origins) {
      if (origins.isEmpty()) {
         return;
      }
      lines.add(InfoText.plain(InfoStyle.HEADING, "Packs and PROMs"));
      for (final Origin origin : origins) {
         lines.add(InfoText.plain(InfoStyle.TEXT, origin.name() + ": " + origin.site() + ". " + origin.account()));
      }
   }

   private static void addMachine(List<InfoLine> lines, final Run run) {
      lines.add(InfoText.field("Model", InfoText.model(run)));
      for (final InfoLine device : InfoText.devices(run)) {
         lines.add(device);
      }
      lines.add(InfoText.field("Drive 0", InfoText.packIn(run.drive0())));
      lines.add(InfoText.field("Drive 1", InfoText.packIn(run.drive1())));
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

   private static String packIn(final String drive) {
      return drive.isEmpty() ? GlobalMembersInfoText.NONE : drive.substring(drive.lastIndexOf('/') + 1);
   }

   private static InfoLine field(final String name, final String value) {
      return new InfoLine(InfoStyle.FIELD, new ArrayList<>(Arrays.asList(new MarkedRun(name, false), new MarkedRun(value, false))));
   }

   public static List<InfoLine> of(final Room room) {
      ArrayList<InfoLine> lines = new ArrayList<>();
      InfoText.addMarked(lines, InfoStyle.DESCRIPTION, room.description());
      InfoText.addCredit(lines, room.background().credit());
      InfoText.addOrigins(lines, Origins.of(room));
      return lines;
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
