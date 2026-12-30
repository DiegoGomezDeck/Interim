package com.consultar.interim.host.help;

import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.Objects;

public class HelpText {

   private static final String INCLUDE     = " data-include=\"";
   private static final String INCLUDE_END = "\">";

   private final String _fragment;

   private static boolean has(final List<String> names, final String name) {
      for (final String each : names) {
         if (Objects.equals(each, name)) {
            return true;
         }
      }
      return false;
   }

   public HelpText(final String fragment) {
      _fragment = fragment;
   }

   public final List<String> sections() {
      ArrayList<String> names   = new ArrayList<>();
      TextScanner       scanner = new TextScanner(_fragment);
      scanner.through(HelpText.INCLUDE);
      while (!scanner.atEnd()) {
         final String name = scanner.through(HelpText.INCLUDE_END);
         if (!HelpText.has(names, name)) {
            names.add(name);
         }
         scanner.through(HelpText.INCLUDE);
      }
      return names;
   }

   public final HelpText with(final Map<String, String> sections) {
      TextScanner scanner = new TextScanner(_fragment);
      String      whole   = scanner.upTo(HelpText.INCLUDE);
      while (scanner.skip(HelpText.INCLUDE)) {
         final String name = scanner.through(HelpText.INCLUDE_END);
         whole += !sections.containsKey(name) ? HelpText.INCLUDE + name + HelpText.INCLUDE_END : ">" + sections.get(name);
         whole += scanner.upTo(HelpText.INCLUDE);
      }
      return new HelpText(whole);
   }

   public final HelpText startedFrom(final String snapshotFile) {
      return new HelpText(new StepsLeft(_fragment, snapshotFile).fragment());
   }

   public final HelpTurns turns(final List<String> labels) {
      return new HelpTurns(_fragment, labels);
   }

   public final String html(final List<String> labels) {
      return new HelpHTML(_fragment, labels).text();
   }

   public void dispose() {
   }

}
