package com.consultar.interim.shared;

import java.util.ArrayList;
import java.util.List;

public class RunCommandsJSON {

   private static final String COMMANDS = "commands";
   private static final String LABEL    = "label";
   private static final String TEXT     = "text";

   private static RunCommand command(final String owner, final FlatJSONObject command, int index) {
      if (!command.hasText(RunCommandsJSON.LABEL) || !command.hasText(RunCommandsJSON.TEXT)) {
         throw new IllegalArgumentException(
               owner + " has command " + String.valueOf(index + 1) + " without a label or a text: a command has both, as strings");
      }
      return new RunCommand(command.text(RunCommandsJSON.LABEL), command.text(RunCommandsJSON.TEXT));
   }

   public static List<RunCommand> read(final String owner, final FlatJSONObject object) {
      ArrayList<RunCommand> commands = new ArrayList<>();
      if (!object.has(RunCommandsJSON.COMMANDS)) {
         return commands;
      }
      if (!object.isList(RunCommandsJSON.COMMANDS)) {
         throw new IllegalArgumentException(owner + " says " + RunCommandsJSON.COMMANDS + " " + object.said(RunCommandsJSON.COMMANDS)
               + ": it is a list of commands, each with a label and a text");
      }
      final List<FlatJSONObject> listed = object.list(RunCommandsJSON.COMMANDS);
      for (int index = 0; index < SharedConversions.toInt(listed.size()); index++) {
         commands.add(RunCommandsJSON.command(owner, listed.get(SharedConversions.toIndex(index)), index));
      }
      return commands;
   }

   public void dispose() {
   }

}
