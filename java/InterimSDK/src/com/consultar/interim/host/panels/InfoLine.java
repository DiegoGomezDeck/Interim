package com.consultar.interim.host.panels;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

public class InfoLine {

   private InfoStyle            _style;
   private ArrayList<MarkedRun> _runs;

   public InfoLine(InfoStyle style, final List<MarkedRun> runs) {
      _style = style;
      _runs  = new ArrayList<>(runs);
   }

   public final InfoStyle style() {
      return _style;
   }

   public final List<MarkedRun> runs() {
      return _runs;
   }

   public final String text() {
      String text = "";
      for (final MarkedRun run : _runs) {
         text += run.text();
      }
      return text;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof InfoLine)) {
         return false;
      }
      final InfoLine other = (InfoLine) object;
      return _style == other._style && _runs.equals(other._runs);
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_style);
      hash = 31 * hash + Objects.hashCode(_runs);
      return hash;
   }

   public void dispose() {
   }

}
