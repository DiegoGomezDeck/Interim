package com.consultar.interim.host.panels;

import java.util.Objects;

public class PanelChange {

   private enum Kind {

      NONE,
      SHOW,
      HIDE;

      public int getValue() {
         return ordinal();
      }

      public static Kind forValue(final int value) {
         return VALUES[value];
      }

      private static final Kind[] VALUES = values();

   }

   private Kind _kind;
   private Edge _edge;

   private PanelChange(Kind kind, Edge edge) {
      _kind = kind;
      _edge = edge;
   }

   public static PanelChange none() {
      return new PanelChange(PanelChange.Kind.NONE, Edge.BOTTOM);
   }

   public static PanelChange show(Edge edge) {
      return new PanelChange(PanelChange.Kind.SHOW, edge);
   }

   public static PanelChange hide(Edge edge) {
      return new PanelChange(PanelChange.Kind.HIDE, edge);
   }

   public final boolean isNone() {
      return _kind == PanelChange.Kind.NONE;
   }

   public final void applyTo(EdgePanels panels) {
      if (_kind == PanelChange.Kind.SHOW) {
         panels.open(_edge);
      }
      if (_kind == PanelChange.Kind.HIDE) {
         panels.close(_edge);
      }
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof PanelChange)) {
         return false;
      }
      final PanelChange other = (PanelChange) object;
      return _kind == other._kind && _edge == other._edge;
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_kind);
      hash = 31 * hash + Objects.hashCode(_edge);
      return hash;
   }

   public void dispose() {
   }

}
