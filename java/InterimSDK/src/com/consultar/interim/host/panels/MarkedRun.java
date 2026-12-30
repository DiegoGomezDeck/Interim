package com.consultar.interim.host.panels;

import java.util.Objects;

public class MarkedRun {

   private String  _text;
   private RunMark _mark;

   private MarkedRun(final String text, RunMark mark) {
      _text = text;
      _mark = mark;
   }

   public MarkedRun(final String text, boolean isCode) {
      this(text, isCode ? RunMark.CODE : RunMark.PLAIN);
   }

   public static MarkedRun lamp(final String text, boolean lit) {
      return new MarkedRun(text, lit ? RunMark.LIT_LAMP : RunMark.UNLIT_LAMP);
   }

   public final String text() {
      return _text;
   }

   public final boolean isCode() {
      return _mark == RunMark.CODE;
   }

   public final boolean isLamp() {
      return _mark == RunMark.UNLIT_LAMP || _mark == RunMark.LIT_LAMP;
   }

   public final boolean isLit() {
      return _mark == RunMark.LIT_LAMP;
   }

   @Override
   public boolean equals(final Object object) {
      if (!(object instanceof MarkedRun)) {
         return false;
      }
      final MarkedRun other = (MarkedRun) object;
      return Objects.equals(_text, other._text) && _mark == other._mark;
   }

   @Override
   public int hashCode() {
      int hash = Objects.hashCode(_text);
      hash = 31 * hash + Objects.hashCode(_mark);
      return hash;
   }

   public void dispose() {
   }

}
