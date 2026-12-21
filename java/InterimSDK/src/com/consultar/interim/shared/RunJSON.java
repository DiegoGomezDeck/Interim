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
   private static final String RUN_FILE_SUFFIX      = ".json";
   private static final String COMMANDS             = "commands";
   private static final String LABEL                = "label";
   private static final String TEXT                 = "text";
   private static final String HOST_ADDRESS         = "hostAddress";
   private static final String OCTAL_DIGITS         = "01234567";
   private static final String FIRST_HOST           = "1";
   private static final String LAST_HOST            = "375";
   private static final int    DEFAULT_HOST_ADDRESS = 042;
   private static final int    ADDRESS_DIGITS       = 3;
   private static final int    OCTAL                = 8;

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
      final String said = RunJSON.saidOf(run, key);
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
      if (!RunJSON.isText(run, RunJSON.HOST_ADDRESS) || !RunJSON.isHostAddress(run.text(RunJSON.HOST_ADDRESS))) {
         throw new IllegalArgumentException("the run " + file + " says " + RunJSON.HOST_ADDRESS + " " + RunJSON.saidOf(run, RunJSON.HOST_ADDRESS)
               + ": it is the Alto's Ethernet host address in octal, " + RunJSON.quoted(RunJSON.FIRST_HOST) + " to "
               + RunJSON.quoted(RunJSON.LAST_HOST));
      }
      return RunJSON.octal(run.text(RunJSON.HOST_ADDRESS));
   }

   private static boolean isHostAddress(final String text) {
      if (SharedConversions.toInt(text.length()) > RunJSON.ADDRESS_DIGITS || IntStream.range(0, text.length())
            .filter((position) -> RunJSON.OCTAL_DIGITS.indexOf(text.charAt(position)) < 0)
            .findFirst()
            .orElse(-1) != -1) {
         return false;
      }
      final int address = RunJSON.octal(text);
      return address >= RunJSON.octal(RunJSON.FIRST_HOST) && address <= RunJSON.octal(RunJSON.LAST_HOST);
   }

   private static int octal(final String digits) {
      return Integer.parseInt(digits, RunJSON.OCTAL);
   }

   private static boolean flag(final String file, final FlatJSONObject run, final String key) {
      if (!run.has(key)) {
         return false;
      }
      if (!run.isBoolean(key)) {
         throw new IllegalArgumentException("the run " + file + " says " + key + " " + RunJSON.saidOf(run, key) + ": it is true or false");
      }
      return run.flag(key);
   }

   private static List<RunCommand> commands(final String file, final FlatJSONObject run) {
      ArrayList<RunCommand> commands = new ArrayList<>();
      if (!run.has(RunJSON.COMMANDS)) {
         return commands;
      }
      if (!run.isList(RunJSON.COMMANDS)) {
         throw new IllegalArgumentException("the run " + file + " says " + RunJSON.COMMANDS + " " + RunJSON.saidOf(run, RunJSON.COMMANDS)
               + ": it is a list of commands, each with a label and a text");
      }
      final List<FlatJSONObject> listed = run.list(RunJSON.COMMANDS);
      for (int index = 0; index < SharedConversions.toInt(listed.size()); index++) {
         commands.add(RunJSON.command(file, listed.get(SharedConversions.toIndex(index)), index));
      }
      return commands;
   }

   private static RunCommand command(final String file, final FlatJSONObject command, int index) {
      if (!RunJSON.isText(command, RunJSON.LABEL) || !RunJSON.isText(command, RunJSON.TEXT)) {
         throw new IllegalArgumentException(
               "the run " + file + " has command " + String.valueOf(index + 1) + " without a label or a text: a command has both, as strings");
      }
      return new RunCommand(command.text(RunJSON.LABEL), command.text(RunJSON.TEXT));
   }

   private static boolean isText(final FlatJSONObject object, final String key) {
      return !object.textOr(key, RunJSON.NONE).isEmpty();
   }

   private static String saidOf(final FlatJSONObject run, final String key) {
      if (run.isList(key)) {
         return "a list";
      }
      if (run.isNull(key)) {
         return "null";
      }
      if (run.isBoolean(key)) {
         return run.flag(key) ? "true" : "false";
      }
      return RunJSON.quoted(run.text(key));
   }

   private static String quoted(final String text) {
      return "\"" + text + "\"";
   }

   private static String nameOf(final String file) {
      final int suffix = file.lastIndexOf(RunJSON.RUN_FILE_SUFFIX);
      return suffix == -1 ? file : file.substring(0, 0 + suffix);
   }

   public static Run read(final String file, final String json) {
      final FlatJSONObject run = RunJSON.objectOf(file, json);
      if (!run.has("drive0")) {
         throw new IllegalArgumentException("the run " + file + " has no drive0: it names the pack of drive 0, or null");
      }
      return new Run(file, run.textOr("name", RunJSON.nameOf(file)), run.textOr("description", RunJSON.NONE), run.textOr("help", RunJSON.NONE),
            run.textOr("screenshot", RunJSON.NONE), RunJSON.choice(file, run, "system", RunJSON.ALTO_I, RunJSON.ALTO_II_XM, RunJSON.ALTO_II_XM),
            RunJSON.choice(file, run, "controlRAM", RunJSON.ONE_K, RunJSON.THREE_K, RunJSON.ONE_K), RunJSON.hostAddress(file, run),
            RunJSON.choice(file, run, "ethernet", RunJSON.NO_CABLE, RunJSON.UDP_CABLE, RunJSON.NO_CABLE), run.textOr("drive0", RunJSON.NONE),
            run.textOr("drive1", RunJSON.NONE), RunJSON.flag(file, run, "featured"), RunJSON.commands(file, run));
   }

   public void dispose() {
   }

}
