package com.consultar.interim.host.help;

import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class HelpTurns {

   private static class Turn {

      public int    machine;
      public String sentence;
      public String steps;

      public Turn(int turnMachine, final String turnSentence, final String turnSteps) {
         machine  = turnMachine;
         sentence = turnSentence;
         steps    = turnSteps;
      }

      public void dispose() {
      }

   }

   private static final String STEP         = "  <li data-machine=\"";
   private static final String SENTENCE     = "\" data-turn=\"";
   private static final String SENTENCE_END = "\">";
   private static final String STEPS        = "<ol>\n" + HelpTurns.STEP;
   private static final String STEPS_END    = "</ol>";
   private static final String DONE         = "<code class=\"skipped\">";
   private static final String DONE_END     = "</code>";
   private static final String STEPS_TITLE  = "Steps";

   private final ArrayList<String> _labels;
   private final boolean           _isToldWhole;
   private String                  _before;
   private ArrayList<Turn>         _turns;
   private String                  _after;
   private final String            _done;

   private void addTheStepsOfTheOnlyAlto(final String steps) {
      if (!steps.isEmpty()) {
         _turns.add(new Turn(0, "", steps));
      }
   }

   private void add(final String step) {
      TextScanner  scanner = new TextScanner(step);
      final String machine = scanner.upTo("\"");
      if (scanner.skip(HelpTurns.SENTENCE)) {
         _turns.add(new Turn(SharedConversions.toIndex(Integer.parseInt(machine)), scanner.upTo(HelpTurns.SENTENCE_END), ""));
      }
      _turns.get(_turns.size() - 1).steps += HelpTurns.STEP + machine;
      while (!scanner.atEnd()) {
         _turns.get(_turns.size() - 1).steps += scanner.next();
      }
   }

   private static String doneIn(final String fragment) {
      TextScanner scanner = new TextScanner(fragment);
      String      done    = "";
      scanner.through(HelpTurns.DONE);
      while (!scanner.atEnd()) {
         done += HelpTurns.DONE + scanner.through(HelpTurns.DONE_END) + HelpTurns.DONE_END;
         scanner.through(HelpTurns.DONE);
      }
      return done;
   }

   private String labelOf(int machine) {
      return machine < _labels.size() ? HelpHTML.escaped(_labels.get(machine)) : "";
   }

   private String buttonOf(int turn, final String kind, final String prefix) {
      final int machine = _turns.get(SharedConversions.toIndex(turn)).machine;
      return "<button type=\"button\" class=\"" + kind + "\" data-turn=\"" + String.valueOf(turn) + "\" data-machine=\"" + String.valueOf(machine)
            + "\">" + prefix + labelOf(machine) + "</button>";
   }

   private String withCommands(final String fragment) {
      return new HelpHTML(fragment, new ArrayList<>()).text();
   }

   public HelpTurns(final String fragment, final List<String> labels) {
      _labels      = new ArrayList<>(labels);
      _isToldWhole = fragment.indexOf(HelpTurns.SENTENCE) == -1;
      _before      = "";
      _turns       = new ArrayList<>();
      _after       = "";
      _done        = HelpTurns.doneIn(fragment);
      if (_isToldWhole) {
         _before = fragment;
         if (_labels.size() == 1) {
            addTheStepsOfTheOnlyAlto(new MainSteps(fragment).html());
         }
         return;
      }
      TextScanner scanner = new TextScanner(fragment);
      _before = scanner.upTo(HelpTurns.STEPS);
      scanner.skip(HelpTurns.STEPS);
      TextScanner steps = new TextScanner(scanner.through("\n" + HelpTurns.STEPS_END) + "\n");
      while (!steps.atEnd()) {
         add(steps.through(HelpTurns.STEP));
      }
      while (!scanner.atEnd()) {
         _after += scanner.next();
      }
   }

   public final int size() {
      return SharedConversions.toInt(_turns.size());
   }

   public final int machineOf(int turn) {
      return SharedConversions.toInt(_turns.get(SharedConversions.toIndex(turn)).machine);
   }

   public final TurnOrder order() {
      ArrayList<Integer> machines = new ArrayList<>();
      for (int turn = 0; turn < size(); turn++) {
         machines.add(machineOf(turn));
      }
      return new TurnOrder(machines);
   }

   public final String titleOf(int turn) {
      if (_isToldWhole) {
         return HelpTurns.STEPS_TITLE;
      }
      return "Turn " + String.valueOf(turn + 1) + " of " + String.valueOf(size());
   }

   public final String room() {
      if (_isToldWhole) {
         return new HelpHTML(_before, _labels).text();
      }
      String html = withCommands(_before) + "<ol class=\"turns\">\n";
      for (int turn = 0; turn < size(); turn++) {
         html += "<li>" + buttonOf(turn, "turn", "") + " <span>" + _turns.get(SharedConversions.toIndex(turn)).sentence + "</span></li>\n";
      }
      return html + HelpTurns.STEPS_END + new HelpHTML(_after, _labels).text();
   }

   public final String whole() {
      String html = room();
      for (int turn = 0; turn < size(); turn++) {
         html += stepsOf(turn);
      }
      return html;
   }

   public final String inTheCards() {
      if (!_isToldWhole || _labels.size() != 1) {
         return whole();
      }
      return _turns.isEmpty() ? _done : stepsOf(0) + _done;
   }

   public final String stepsOf(int turn) {
      if (_isToldWhole) {
         return withCommands(_turns.get(SharedConversions.toIndex(turn)).steps);
      }
      final String steps = "<ol class=\"steps\">\n" + withCommands(_turns.get(SharedConversions.toIndex(turn)).steps) + HelpTurns.STEPS_END;
      return turn + 1 == size() ? steps : steps + "\n" + buttonOf(turn + 1, "turn next", "Next: ");
   }

   public void dispose() {
   }

}
