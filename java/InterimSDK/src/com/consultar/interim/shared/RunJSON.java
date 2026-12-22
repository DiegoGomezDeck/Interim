package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class RunJSON {

   private static final String ALTO_I               = "Alto I";
   private static final String ALTO_II_XM           = "Alto II XM";
   private static final String ONE_K                = "1K";
   private static final String THREE_K              = "3K";
   private static final String NONE                 = "";
   private static final String NO_CABLE             = "none";
   private static final String UDP_CABLE            = "udp";
   private static final String COMMANDS             = "commands";
   private static final String LABEL                = "label";
   private static final String TEXT                 = "text";
   private static final String HOST_ADDRESS         = "hostAddress";
   private static final int    DEFAULT_HOST_ADDRESS = 042;
   private static final String PRINTER              = "printer";
   private static final String DOVER                = "dover";
   private static final String TRIDENT              = "trident";
   private static final int    TRIDENT_DRIVES       = 8;

   private static FlatJSONObject objectOf(final String file, final String json) {
      try {
         return new FlatJSONObject(json);
      }
      catch (final IllegalArgumentException notJSON) {
         throw new IllegalArgumentException("the run " + file + " is not JSON (" + notJSON.getMessage() + ")");
      }
   }

   private static String choice(final String file, final FlatJSONObject run, final String key, final String first, final String second,
                                final String standard) {
      if (!run.has(key)) {
         return standard;
      }
      final String said = run.said(key);
      if (!Objects.equals(said, RunJSON.quoted(first)) && !Objects.equals(said, RunJSON.quoted(second))) {
         throw new IllegalArgumentException(
               "the run " + file + " says " + key + " " + said + ": it is " + RunJSON.quoted(first) + " or " + RunJSON.quoted(second));
      }
      return run.text(key);
   }

   private static int hostAddress(final String file, final FlatJSONObject run) {
      if (!run.has(RunJSON.HOST_ADDRESS)) {
         return RunJSON.DEFAULT_HOST_ADDRESS;
      }
      if (!run.hasText(RunJSON.HOST_ADDRESS) || !HostAddress.isHostAddress(run.text(RunJSON.HOST_ADDRESS))) {
         throw new IllegalArgumentException(
               "the run " + file + " says " + RunJSON.HOST_ADDRESS + " " + HostAddress.complaintAbout(run.said(RunJSON.HOST_ADDRESS)));
      }
      return HostAddress.of(run.text(RunJSON.HOST_ADDRESS));
   }

   private static boolean flag(final String file, final FlatJSONObject run, final String key) {
      if (!run.has(key)) {
         return false;
      }
      if (!run.isBoolean(key)) {
         throw new IllegalArgumentException("the run " + file + " says " + key + " " + run.said(key) + ": it is true or false");
      }
      return run.flag(key);
   }

   private static boolean printsOnDover(final String file, final FlatJSONObject run) {
      if (!run.has(RunJSON.PRINTER) || run.isNull(RunJSON.PRINTER)) {
         return false;
      }
      if (!Objects.equals(run.said(RunJSON.PRINTER), RunJSON.quoted(RunJSON.DOVER))) {
         throw new IllegalArgumentException("the run " + file + " says " + RunJSON.PRINTER + " " + run.said(RunJSON.PRINTER) + ": it is "
               + RunJSON.quoted(RunJSON.DOVER) + " or null");
      }
      return true;
   }

   private static List<RunCommand> commands(final String file, final FlatJSONObject run) {
      ArrayList<RunCommand> commands = new ArrayList<>();
      if (!run.has(RunJSON.COMMANDS)) {
         return commands;
      }
      if (!run.isList(RunJSON.COMMANDS)) {
         throw new IllegalArgumentException("the run " + file + " says " + RunJSON.COMMANDS + " " + run.said(RunJSON.COMMANDS)
               + ": it is a list of commands, each with a label and a text");
      }
      final List<FlatJSONObject> listed = run.list(RunJSON.COMMANDS);
      for (int index = 0; index < SharedConversions.toInt(listed.size()); index++) {
         commands.add(RunJSON.command(file, listed.get(SharedConversions.toIndex(index)), index));
      }
      return commands;
   }

   private static List<String> tridents(final String file, final FlatJSONObject run) {
      ArrayList<String> tridents = new ArrayList<>();
      if (!RunJSON.hasTridentDrive(run)) {
         return tridents;
      }
      for (int drive = 0; drive < RunJSON.TRIDENT_DRIVES; drive++) {
         tridents.add(RunJSON.trident(file, run, RunJSON.TRIDENT + String.valueOf(drive)));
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

   private static String trident(final String file, final FlatJSONObject run, final String key) {
      if (run.isBoolean(key) || run.isList(key)) {
         throw new IllegalArgumentException("the run " + file + " says " + key + " " + run.said(key) + ": it names a Trident pack, or null");
      }
      return run.textOr(key, RunJSON.NONE);
   }

   private static RunCommand command(final String file, final FlatJSONObject command, int index) {
      if (!command.hasText(RunJSON.LABEL) || !command.hasText(RunJSON.TEXT)) {
         throw new IllegalArgumentException(
               "the run " + file + " has command " + String.valueOf(index + 1) + " without a label or a text: a command has both, as strings");
      }
      return new RunCommand(command.text(RunJSON.LABEL), command.text(RunJSON.TEXT));
   }

   private static String quoted(final String text) {
      return "\"" + text + "\"";
   }

   public static Run read(final String file, final String json) {
      final FlatJSONObject run = RunJSON.objectOf(file, json);
      if (!run.has("drive0")) {
         throw new IllegalArgumentException("the run " + file + " has no drive0: it names the pack of drive 0, or null");
      }
      return new Run(file, run.textOr("name", JSONFileName.nameOf(file)), run.textOr("description", RunJSON.NONE), run.textOr("help", RunJSON.NONE),
            run.textOr("screenshot", RunJSON.NONE), RunJSON.choice(file, run, "system", RunJSON.ALTO_I, RunJSON.ALTO_II_XM, RunJSON.ALTO_II_XM),
            RunJSON.choice(file, run, "controlRAM", RunJSON.ONE_K, RunJSON.THREE_K, RunJSON.ONE_K), RunJSON.hostAddress(file, run),
            RunJSON.choice(file, run, "ethernet", RunJSON.NO_CABLE, RunJSON.UDP_CABLE, RunJSON.NO_CABLE), run.textOr("drive0", RunJSON.NONE),
            run.textOr("drive1", RunJSON.NONE), RunJSON.flag(file, run, "featured"), RunJSON.printsOnDover(file, run), RunJSON.commands(file, run),
            RunJSON.tridents(file, run), BackgroundJSON.read("the run " + file, run));
   }

   public void dispose() {
   }

}
