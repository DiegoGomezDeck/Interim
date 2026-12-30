package com.consultar.interim.host.panels;

import com.consultar.interim.host.help.CurrentTurn;
import com.consultar.interim.host.help.HelpPage;
import com.consultar.interim.host.help.HelpTurns;
import com.consultar.interim.shared.Room;
import com.consultar.interim.shared.RunFolder;
import java.util.ArrayList;

public class TurnGuide {

   private static final String COMMANDS = "class=\"moreCommands\"";

   private final HelpPage  _page;
   private final Room      _room;
   private final String    _demo;
   private final HelpTurns _turns;
   private CurrentTurn     _current;

   private HelpTurns turnsOfTheRoom() {
      try {
         return _page.turnsOf(_room, _demo);
      }
      catch (final IllegalStateException ignored1) {
         return new HelpTurns("", new ArrayList<>());
      }
   }

   private int turnOf(int machine) {
      return _current.of(machine);
   }

   public TurnGuide(RunFolder help, final Room room, final String demo) {
      this(help, room, demo, "");
   }

   public TurnGuide(RunFolder help, final Room room, final String demo, final String snapshotFile) {
      _page    = new HelpPage(help, snapshotFile);
      _room    = room;
      _demo    = demo;
      _turns   = turnsOfTheRoom();
      _current = new CurrentTurn(_turns.order());
   }

   public final boolean has(int turn) {
      return turn >= 0 && turn < _turns.size();
   }

   public final boolean guides(int machine) {
      return _current.of(machine) != null;
   }

   public final int current() {
      return _current.number();
   }

   public final int machineOf(int turn) {
      return _turns.machineOf(turn);
   }

   public final void goTo(int turn) {
      _current.goTo(turn);
   }

   public final String title(int machine) {
      return _turns.titleOf(turnOf(machine));
   }

   public final String steps(int machine) {
      return _page.stepsOf(_room, _demo, turnOf(machine));
   }

   public final String moreCommands(int machine) {
      try {
         final String page = _page.moreCommandsOf(_room, _demo, machine);
         return page.indexOf(TurnGuide.COMMANDS) == -1 ? "" : page;
      }
      catch (final IllegalStateException ignored1) {
         return "";
      }
   }

   public void dispose() {
   }

}
