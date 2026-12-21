package com.consultar.interim.shared;

public class PlannedMachine {

   private static final int NO_HOST_ADDRESS = 0;

   private String  _run;
   private String  _label;
   private boolean _hasHostAddress;
   private int     _hostAddress;

   public PlannedMachine(final String run, final String label) {
      _run            = run;
      _label          = label;
      _hasHostAddress = false;
      _hostAddress    = PlannedMachine.NO_HOST_ADDRESS;
   }

   public PlannedMachine(final String run, final String label, int hostAddress) {
      _run            = run;
      _label          = label;
      _hasHostAddress = true;
      _hostAddress    = hostAddress;
   }

   public final String run() {
      return _run;
   }

   public final String label() {
      return _label;
   }

   public final boolean hasHostAddress() {
      return _hasHostAddress;
   }

   public final int hostAddress() {
      return _hostAddress;
   }

   public final Run runAsPlanned(final Run run) {
      return _hasHostAddress ? run.onHostAddress(_hostAddress) : new Run(run);
   }

   public void dispose() {
   }

}
