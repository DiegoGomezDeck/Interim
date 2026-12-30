package com.consultar.interim.host.help;

import com.consultar.interim.shared.TextPrefix;

public class StepsLeft {

   private static final String SKIPPED         = "\n  <li data-skipped=\"";
   private static final String ONLY            = "\n  <li data-only=\"";
   private static final String STEP            = "\n  <li";
   private static final String STEP_END        = "\n  </li>";
   private static final String STEPS_END       = "\n</ol>";
   private static final String TURN            = " data-turn=\"";
   private static final String TURN_LEFT       = " data-turn-left=\"";
   private static final String NO_STEPS        = "<ol>";
   private static final String COMMAND         = "<code class=\"type\">";
   private static final String SKIPPED_COMMAND = "<code class=\"skipped\">";
   private static final String SKIPPED_STEPS   = "<details class=\"skipped\"><summary>The other steps of the demo</summary>\n<ol>";
   private static final String WHOLE_HELP      = "<details class=\"skipped\"><summary>How to do it from scratch</summary>\n";
   private static final String FOLD_END        = "\n</details>";
   private static final String EXTENSION       = ".snapshot";

   private final String  _snapshot;
   private final boolean _isKnown;
   private TextScanner   _scanner;
   private boolean       _isInTheSteps;
   private String        _html;
   private String        _skipped;

   private void addNext() {
      if (_scanner.skip(StepsLeft.SKIPPED)) {
         addUnlessSkipped();
      }
      else if (_scanner.skip(StepsLeft.ONLY)) {
         addIfOfThisStart();
      }
      else if (_scanner.skip(StepsLeft.TURN_LEFT)) {
         addTurnOfThisStart();
      }
      else if (_isInTheSteps && _scanner.skip(StepsLeft.STEPS_END)) {
         addEndOfTheSteps();
      }
      else {
         _html += _scanner.next();
      }
   }

   private void addUnlessSkipped() {
      final boolean isSkipped = isOfThisStart(_scanner.through("\""));
      final String  step      = takeStep();
      if (isSkipped) {
         _skipped += StepsLeft.onlyToRead(step);
      }
      else {
         _html += step;
      }
   }

   private void addIfOfThisStart() {
      final boolean isLeft = isOfThisStart(_scanner.through("\""));
      final String  step   = takeStep();
      _html += isLeft ? step : "";
   }

   private void addEndOfTheSteps() {
      _isInTheSteps = false;
      if (_skipped.isEmpty()) {
         _html += StepsLeft.STEPS_END;
         return;
      }
      closeTheStepsLeft();
      _html += StepsLeft.SKIPPED_STEPS + _skipped + StepsLeft.STEPS_END + StepsLeft.FOLD_END;
   }

   private void closeTheStepsLeft() {
      final int noSteps = _html.lastIndexOf(StepsLeft.NO_STEPS);
      if (noSteps != -1 && noSteps + StepsLeft.NO_STEPS.length() == _html.length()) {
         _html = _html.substring(0, 0 + noSteps);
      }
      else {
         _html += StepsLeft.STEPS_END + "\n";
      }
   }

   private void addTurnOfThisStart() {
      final String turn = _scanner.through("\"");
      _html += _isKnown ? StepsLeft.TURN + turn + "\"" : "";
   }

   private String takeStep() {
      _isInTheSteps = true;
      return StepsLeft.STEP + _scanner.through(StepsLeft.STEP_END) + StepsLeft.STEP_END;
   }

   private boolean isOfThisStart(final String snapshots) {
      return _isKnown && StepsLeft.lists(snapshots, _snapshot);
   }

   private static String nameOf(final String snapshotFile) {
      final String name = snapshotFile.substring(snapshotFile.lastIndexOf('/') + 1);
      return TextPrefix.upTo(name, name.lastIndexOf(StepsLeft.EXTENSION));
   }

   private static boolean isKnown(final String fragment, final String snapshot) {
      TextScanner scanner = new TextScanner(fragment);
      scanner.through(StepsLeft.SKIPPED);
      while (!scanner.atEnd()) {
         if (!snapshot.isEmpty() && StepsLeft.lists(scanner.upTo("\""), snapshot)) {
            return true;
         }
         scanner.through(StepsLeft.SKIPPED);
      }
      return false;
   }

   private static boolean lists(final String snapshots, final String snapshot) {
      return (" " + snapshots + " ").indexOf(" " + snapshot + " ") != -1;
   }

   private static String onlyToRead(final String step) {
      TextScanner scanner = new TextScanner(step);
      String      text    = "";
      while (!scanner.atEnd()) {
         if (scanner.skip(StepsLeft.COMMAND)) {
            text += StepsLeft.SKIPPED_COMMAND;
         }
         else if (scanner.skip(StepsLeft.TURN)) {
            scanner.through("\"");
         }
         else {
            text += scanner.next();
         }
      }
      return text;
   }

   public StepsLeft(final String fragment, final String snapshotFile) {
      _snapshot     = StepsLeft.nameOf(snapshotFile);
      _isKnown      = StepsLeft.isKnown(fragment, _snapshot);
      _scanner      = new TextScanner(fragment);
      _isInTheSteps = false;
      _html         = "";
      _skipped      = "";
   }

   public final String fragment() {
      while (!_scanner.atEnd()) {
         addNext();
      }
      return _snapshot.isEmpty() || _isKnown ? _html : StepsLeft.WHOLE_HELP + _html + StepsLeft.FOLD_END;
   }

   public void dispose() {
   }

}
