package com.consultar.interim.shared;

public class RunCommand {

   private static final char RETURN    = '\r';
   private static final char BACKQUOTE = '`';

   private String _label;
   private String _text;

   private boolean runsItsLine() {
      return !_text.isEmpty() && _text.charAt(_text.length() - 1) == RunCommand.BACKQUOTE;
   }

   public RunCommand(final String label, final String text) {
      _label = label;
      _text  = text;
   }

   public final String label() {
      return _label;
   }

   public final String text() {
      return _text;
   }

   public final String typed() {
      return runsItsLine() ? _text : _text + RunCommand.RETURN;
   }

   public void dispose() {
   }

}
