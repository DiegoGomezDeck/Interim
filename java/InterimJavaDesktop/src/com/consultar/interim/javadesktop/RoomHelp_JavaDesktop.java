package com.consultar.interim.javadesktop;

import com.consultar.interim.host.help.*;
import com.consultar.interim.host.panels.*;
import com.consultar.interim.shared.*;

public class RoomHelp_JavaDesktop {

   public static final String NO_SNAPSHOT = ".snapshot";

   private final HelpPage                _page;
   private final RunArgument_JavaDesktop _argument;
   private final TurnGuide               _guide;

   public RoomHelp_JavaDesktop(final RunFolder help, final RunArgument_JavaDesktop argument) {
      final String snapshot = snapshotFileOf(argument);
      _page     = new HelpPage(help, snapshot);
      _argument = argument;
      _guide    = new TurnGuide(help, argument.room(), argument.demo(), snapshot);
   }

   private static String snapshotFileOf(final RunArgument_JavaDesktop argument) {
      return argument.snapshot().file().isEmpty() ? NO_SNAPSHOT : argument.snapshot().file();
   }

   public String ofTheRoom() {
      if (_argument.notes().isEmpty()) {
         return HelpLinks_JavaDesktop.of(_page.of(_argument.room(), _argument.demo()));
      }
      return HelpLinks_JavaDesktop.of(_page.of(_argument.room(), _argument.demo(), _argument.snapshot(), _argument.notes()));
   }

   public String usingInterim() {
      return HelpLinks_JavaDesktop.of(_page.usingInterim());
   }

   public String description() {
      return HelpLinks_JavaDesktop.of(_page.descriptionOf(_argument.room(), _argument.demo()));
   }

   public TurnGuide guide() {
      return _guide;
   }

}
