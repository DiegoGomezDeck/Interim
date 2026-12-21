package com.consultar.interim.shared;

public class RunCommand {

   private static final char RETURN = '\r';

   private String _label;
   private String _text;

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
      return _text + RunCommand.RETURN;
   }

   public void dispose() {
   }

}
