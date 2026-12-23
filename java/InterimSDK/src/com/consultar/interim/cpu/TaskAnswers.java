package com.consultar.interim.cpu;

public class TaskAnswers {

   private boolean _emulated;
   private boolean _replacesLoadR;
   private short   _busAND;
   private int     _rsel;

   public TaskAnswers() {
      _emulated      = true;
      _replacesLoadR = false;
      _busAND        = Bus.UNDRIVEN;
      _rsel          = 0;
   }

   public final void startFor(final MicroInstruction instruction) {
      _emulated      = true;
      _replacesLoadR = false;
      _busAND        = Bus.UNDRIVEN;
      _rsel          = instruction.rsel();
   }

   public final void refuse() {
      _emulated = false;
   }

   public final void replaceLoadR() {
      _replacesLoadR = true;
   }

   public final void andOntoTheBUS(short word) {
      _busAND = word;
   }

   public final void selectR(int rsel) {
      _rsel = rsel;
   }

   public final boolean isEmulated() {
      return _emulated;
   }

   public final boolean replacesLoadR() {
      return _replacesLoadR;
   }

   public final short busAND() {
      return _busAND;
   }

   public final int rsel() {
      return _rsel;
   }

   public void dispose() {
   }

}
