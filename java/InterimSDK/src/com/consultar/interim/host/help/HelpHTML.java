package com.consultar.interim.host.help;

import com.consultar.interim.shared.RunCommand;
import com.consultar.interim.shared.SharedConversions;
import java.util.ArrayList;
import java.util.List;

public class HelpHTML {

   private static final String STEP        = "<li data-machine=\"";
   private static final String TITLE       = "<h3>";
   private static final String COMMAND     = "<code class=\"type\">";
   private static final String COMMAND_END = "</code>";

   private final ArrayList<String> _labels;
   private TextScanner             _fragment;
   private int                     _machine;
   private boolean                 _isStepUntitled;
   private String                  _html;

   private void addNext() {
      if (_fragment.skip(HelpHTML.STEP)) {
         addStep();
      }
      else if (_fragment.skip(HelpHTML.TITLE)) {
         addTitle();
      }
      else if (_fragment.skip(HelpHTML.COMMAND)) {
         addButton();
      }
      else {
         _html += _fragment.next();
      }
   }

   private void addStep() {
      final String machine = _fragment.upTo("\"");
      _machine         = SharedConversions.toIndex(Integer.parseInt(machine));
      _isStepUntitled  = true;
      _html           += HelpHTML.STEP + machine;
   }

   private void addTitle() {
      _html += HelpHTML.TITLE;
      if (namesItsMachine()) {
         _html += "<b class=\"machine\">" + HelpHTML.escaped(_labels.get(_machine)) + "</b> ";
      }
      _isStepUntitled = false;
   }

   private void addButton() {
      _html += HelpHTML.buttonThatTypes(_fragment.through(HelpHTML.COMMAND_END), _machine);
   }

   private boolean namesItsMachine() {
      return _isStepUntitled && _labels.size() > 1 && _machine < _labels.size();
   }

   private static String replaced(final String text, char character, final String entity) {
      String result = "";
      for (int index = 0; index < text.length(); index++) {
         final char each = text.charAt(index);
         if (each == character) {
            result += entity;
         }
         else {
            result += each;
         }
      }
      return result;
   }

   public HelpHTML(final String fragment, final List<String> labels) {
      _labels         = new ArrayList<>(labels);
      _fragment       = new TextScanner(fragment);
      _machine        = 0;
      _isStepUntitled = false;
      _html           = "";
   }

   public final String text() {
      while (!_fragment.atEnd()) {
         addNext();
      }
      return _html;
   }

   public static String buttonThatTypes(final String command, int machine) {
      final String typed = HelpHTML.replaced(HelpHTML.replaced(new RunCommand("", command).typed(), '"', "&quot;"), '\r', "&#13;");
      return "<button type=\"button\" class=\"type\" data-machine=\"" + String.valueOf(machine) + "\" data-typed=\"" + typed + "\">Type <code>"
            + command + HelpHTML.COMMAND_END + "</button>";
   }

   public static String escaped(final String plain) {
      return HelpHTML.replaced(HelpHTML.replaced(plain, '&', "&amp;"), '<', "&lt;");
   }

   public void dispose() {
   }

}
