package com.consultar.interim.host.help;

import com.consultar.interim.shared.RunCommand;
import java.util.ArrayList;
import java.util.List;

public class MoreCommands {

   private final ArrayList<RunCommand> _commands;
   private final int                   _machine;

   private String buttonOf(final RunCommand command) {
      return HelpHTML.buttonThatTypes(HelpHTML.escaped(command.text()), _machine);
   }

   private boolean isIn(final String html, final RunCommand command) {
      final String text = MoreCommands.withAngleBrackets(html);
      return text.indexOf(MoreCommands.withAngleBrackets(buttonOf(command))) != -1
            || text.indexOf(MoreCommands.withAngleBrackets(MoreCommands.skippedCodeOf(command))) != -1;
   }

   private static String skippedCodeOf(final RunCommand command) {
      return "<code class=\"skipped\">" + HelpHTML.escaped(command.text()) + "</code>";
   }

   private static String withAngleBrackets(final String html) {
      TextScanner scanner = new TextScanner(html);
      String      text    = scanner.upTo(GlobalMembersMoreCommands.ENTITY);
      while (scanner.skip(GlobalMembersMoreCommands.ENTITY)) {
         text += ">" + scanner.upTo(GlobalMembersMoreCommands.ENTITY);
      }
      return text;
   }

   public MoreCommands(final List<RunCommand> commands, int machine) {
      _commands = new ArrayList<>(commands);
      _machine  = machine;
   }

   public final String missingIn(final String html) {
      String items = "";
      for (final RunCommand command : _commands) {
         if (!isIn(html, command)) {
            items += "<li><span>" + HelpHTML.escaped(command.label()) + "</span> " + buttonOf(command) + "</li>\n";
         }
      }
      return items.isEmpty() ? "" : "<h3>More commands</h3>\n<ul class=\"moreCommands\">\n" + items + "</ul>";
   }

   public void dispose() {
   }

}
