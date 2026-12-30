package com.consultar.interim.host.panels;

import com.consultar.interim.shared.RunCommand;
import java.util.List;

public class RunCommandsCaption {

   public static String title() {
      return GlobalMembersRunCommandsCaption.TITLE;
   }

   public static String detail(final List<RunCommand> commands) {
      return RunCommandsCaption.isMenu(commands) ? String.valueOf(commands.size()) + " commands" : commands.get(0).text();
   }

   public static boolean isMenu(final List<RunCommand> commands) {
      return commands.size() > 1;
   }

   public void dispose() {
   }

}
