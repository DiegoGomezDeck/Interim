package com.consultar.interim.javadesktop;

import java.util.*;
import com.consultar.interim.host.help.*;
import com.consultar.interim.host.panels.*;

public final class InfoHTML_JavaDesktop {

   private static final String MUTED   = "#9aa1ab";
   private static final String BETWEEN = "&nbsp;&nbsp;";

   private InfoHTML_JavaDesktop() {
   }

   public static String of(final List<InfoLine> lines) {
      final StringBuilder html = new StringBuilder("<html><body>");
      for (final InfoLine line : lines) {
         html.append(htmlOf(line));
      }
      return html.append("</body></html>").toString();
   }

   private static String htmlOf(final InfoLine line) {
      switch (line.style()) {
         case HEADING:
            return "<h4>" + HelpHTML.escaped(line.text().toUpperCase(Locale.ROOT)) + "</h4>";
         case FIELD:
            return "<p><font color=\"" + MUTED + "\">" + HelpHTML.escaped(line.runs().get(0).text()) + "</font>" + BETWEEN + HelpHTML.escaped(line.runs().get(line.runs().size() - 1).text()) + "</p>";
         default:
            return "<p>" + runsOf(line) + "</p>";
      }
   }

   private static String runsOf(final InfoLine line) {
      final StringBuilder html = new StringBuilder();
      for (final MarkedRun run : line.runs()) {
         final String text = HelpHTML.escaped(run.text());
         html.append(run.isCode() ? "<code>" + text + "</code>" : text);
      }
      return html.toString();
   }

}
