package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import java.util.stream.IntStream;

public class RunJSON {

   private static final String ALTO_I               = "Alto I";
   private static final String ALTO_II_XM           = "Alto II XM";
   private static final String ONE_K                = "1K";
   private static final String THREE_K              = "3K";
   private static final String NONE                 = "";
   private static final String NO_CABLE             = "none";
   private static final String UDP_CABLE            = "udp";
   private static final String HOST_ADDRESS         = "hostAddress";
   private static final int    DEFAULT_HOST_ADDRESS = 042;
   private static final String POWER                = "power";
   private static final String PRINTER              = "printer";
   private static final String DOVER                = "dover";
   private static final String UTILITY_PORT         = "utilityPort";
   private static final String TRIDENT              = "trident";
   private static final int    TRIDENT_DRIVES       = 8;
   private static final String ROMS                 = "roms";
   private static final String ROMS_FOLDER          = "roms/";
   private static final String ROM_FOLDER_LETTERS   = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

   private static FlatJSONObject objectOf(final String file, final String json) {
      try {
         return new FlatJSONObject(json);
      }
      catch (final IllegalArgumentException notJSON) {
         throw new IllegalArgumentException(RunJSON.nameOf(file) + " is not JSON (" + notJSON.getMessage() + ")");
      }
   }

   private static String choice(final String owner, final FlatJSONObject run, final String key, final String first, final String second,
                                final String standard) {
      if (!run.has(key)) {
         return standard;
      }
      final String said = run.said(key);
      if (!Objects.equals(said, RunJSON.quoted(first)) && !Objects.equals(said, RunJSON.quoted(second))) {
         throw new IllegalArgumentException(
               owner + " says " + key + " " + said + ": it is " + RunJSON.quoted(first) + " or " + RunJSON.quoted(second));
      }
      return run.text(key);
   }

   private static int hostAddress(final String owner, final FlatJSONObject run) {
      if (!run.has(RunJSON.HOST_ADDRESS)) {
         return RunJSON.DEFAULT_HOST_ADDRESS;
      }
      if (!run.hasText(RunJSON.HOST_ADDRESS) || !HostAddress.isHostAddress(run.text(RunJSON.HOST_ADDRESS))) {
         throw new IllegalArgumentException(
               owner + " says " + RunJSON.HOST_ADDRESS + " " + HostAddress.complaintAbout(run.said(RunJSON.HOST_ADDRESS)));
      }
      return HostAddress.of(run.text(RunJSON.HOST_ADDRESS));
   }

   private static String power(final String owner, final FlatJSONObject run) {
      if (!run.has(RunJSON.POWER)) {
         return Run.AUTO_AND_BUTTON;
      }
      if (!run.hasText(RunJSON.POWER) || !RunJSON.isPower(run.text(RunJSON.POWER))) {
         throw new IllegalArgumentException(owner + " says " + RunJSON.POWER + " " + run.said(RunJSON.POWER) + ": it is "
               + RunJSON.quoted(Run.AUTO_AND_BUTTON) + ", " + RunJSON.quoted(Run.AUTO) + " or " + RunJSON.quoted(Run.BUTTON));
      }
      return run.text(RunJSON.POWER);
   }

   private static boolean isPower(final String text) {
      return Objects.equals(text, Run.AUTO_AND_BUTTON) || Objects.equals(text, Run.AUTO) || Objects.equals(text, Run.BUTTON);
   }

   private static boolean printsOnDover(final String owner, final FlatJSONObject run) {
      return RunJSON.isFitted(owner, run, RunJSON.PRINTER, RunJSON.DOVER);
   }

   private static String utilityPort(final String owner, final FlatJSONObject run) {
      if (!run.has(RunJSON.UTILITY_PORT) || run.isNull(RunJSON.UTILITY_PORT)) {
         return RunJSON.NONE;
      }
      final String said = run.said(RunJSON.UTILITY_PORT);
      if (!Objects.equals(said, RunJSON.quoted(Run.LOUDSPEAKER)) && !Objects.equals(said, RunJSON.quoted(Run.HYTYPE))) {
         throw new IllegalArgumentException(owner + " says " + RunJSON.UTILITY_PORT + " " + said + ": it is " + RunJSON.quoted(Run.LOUDSPEAKER) + ", "
               + RunJSON.quoted(Run.HYTYPE) + " or null");
      }
      return run.text(RunJSON.UTILITY_PORT);
   }

   private static boolean isFitted(final String owner, final FlatJSONObject run, final String key, final String device) {
      if (!run.has(key) || run.isNull(key)) {
         return false;
      }
      if (!Objects.equals(run.said(key), RunJSON.quoted(device))) {
         throw new IllegalArgumentException(owner + " says " + key + " " + run.said(key) + ": it is " + RunJSON.quoted(device) + " or null");
      }
      return true;
   }

   private static List<String> tridents(final String owner, final FlatJSONObject run) {
      ArrayList<String> tridents = new ArrayList<>();
      if (!RunJSON.hasTridentDrive(run)) {
         return tridents;
      }
      for (int drive = 0; drive < RunJSON.TRIDENT_DRIVES; drive++) {
         tridents.add(RunJSON.pack(owner, run, RunJSON.TRIDENT + String.valueOf(drive), "a Trident pack"));
      }
      return tridents;
   }

   private static boolean hasTridentDrive(final FlatJSONObject run) {
      for (int drive = 0; drive < RunJSON.TRIDENT_DRIVES; drive++) {
         if (run.has(RunJSON.TRIDENT + String.valueOf(drive))) {
            return true;
         }
      }
      return false;
   }

   private static String roms(final String owner, final FlatJSONObject run) {
      if (!run.has(RunJSON.ROMS) || run.isNull(RunJSON.ROMS)) {
         return RunJSON.NONE;
      }
      if (!run.hasText(RunJSON.ROMS) || !RunJSON.isROMFolder(run.text(RunJSON.ROMS))) {
         throw new IllegalArgumentException(owner + " says " + RunJSON.ROMS + " " + run.said(RunJSON.ROMS) + ": it is "
               + RunJSON.quoted(RunJSON.ROMS_FOLDER) + " and the name of a folder there, of letters, digits, - and _, or null");
      }
      return run.text(RunJSON.ROMS);
   }

   private static boolean isROMFolder(final String text) {
      return text.length() > RunJSON.ROMS_FOLDER.length() && Objects.equals(text.substring(0, 0 + RunJSON.ROMS_FOLDER.length()), RunJSON.ROMS_FOLDER)
            && RunJSON.isROMFolderName(text.substring(RunJSON.ROMS_FOLDER.length()));
   }

   private static boolean isROMFolderName(final String name) {
      return IntStream.range(0, name.length())
            .filter((position) -> RunJSON.ROM_FOLDER_LETTERS.indexOf(name.charAt(position)) < 0)
            .findFirst()
            .orElse(-1) == -1;
   }

   private static String pack(final String owner, final FlatJSONObject run, final String key, final String named) {
      if (run.isBoolean(key) || run.isList(key)) {
         throw new IllegalArgumentException(owner + " says " + key + " " + run.said(key) + ": it names " + named + ", or null");
      }
      return run.textOr(key, RunJSON.NONE);
   }

   private static String quoted(final String text) {
      return "\"" + text + "\"";
   }

   public static Run read(final String file, final String json) {
      return RunJSON.runOf(RunJSON.nameOf(file), file, RunJSON.objectOf(file, json));
   }

   public static String nameOf(final String file) {
      return "the run " + file;
   }

   public static Run runOf(final String owner, final String file, final FlatJSONObject run) {
      if (!run.has("drive0")) {
         throw new IllegalArgumentException(owner + " has no drive0: it names the pack of drive 0, or null");
      }
      return new Run(file, run.textOr("name", JSONFileName.nameOf(file)), run.textOr("description", RunJSON.NONE), run.textOr("help", RunJSON.NONE),
            run.textOr("screenshot", RunJSON.NONE), RunJSON.choice(owner, run, "system", RunJSON.ALTO_I, RunJSON.ALTO_II_XM, RunJSON.ALTO_II_XM),
            RunJSON.choice(owner, run, "controlRAM", RunJSON.ONE_K, RunJSON.THREE_K, RunJSON.ONE_K), RunJSON.hostAddress(owner, run),
            RunJSON.choice(owner, run, "ethernet", RunJSON.NO_CABLE, RunJSON.UDP_CABLE, RunJSON.NO_CABLE),
            RunJSON.pack(owner, run, "drive0", "the pack of drive 0"), RunJSON.pack(owner, run, "drive1", "the pack of drive 1"),
            FlagJSON.read(owner, run, "featured"), RunJSON.printsOnDover(owner, run), RunJSON.utilityPort(owner, run),
            FlagJSON.read(owner, run, "playsAudioDAC"), TopicsJSON.read(owner, run), RunCommandsJSON.read(owner, run), RunJSON.tridents(owner, run),
            BackgroundJSON.read(owner, run), RunJSON.power(owner, run), RunJSON.roms(owner, run)).withBootKeys(BootKeysJSON.read(owner, run));
   }

   public void dispose() {
   }

}
