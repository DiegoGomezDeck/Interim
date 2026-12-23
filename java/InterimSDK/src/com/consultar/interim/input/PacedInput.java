package com.consultar.interim.input;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.system.AltoHardware;
import com.consultar.interim.words.Conversions;

public class PacedInput {

   private InputPacer _pacer;
   private PastedText _pastedText;
   private MouseHand  _mouseHand;
   private InputRest  _rest;

   private boolean staysAtRest() {
      if (!_rest.isKnown() && isAtRest()) {
         _rest.remember();
      }
      return _rest.isKnown();
   }

   public PacedInput(InputDevices devices) {
      _pacer      = new InputPacer(devices);
      _pastedText = new PastedText();
      _mouseHand  = new MouseHand(devices.mouse());
      _rest       = new InputRest();
      _pacer.connect(_rest);
      _mouseHand.connect(_rest);
   }

   public final InputPacer pacer() {
      return _pacer;
   }

   public final MouseHand mouseHand() {
      return _mouseHand;
   }

   public final void mouseMoved(int dx, int dy) {
      _mouseHand.move(dx, dy);
   }

   public final void paste(final String text) {
      _rest.inputArrived();
      for (int index = 0; index < Conversions.lengthOf(text); index++) {
         _pastedText.add(Conversions.codeAt(text, index));
      }
   }

   public final boolean isAtRest() {
      return _pastedText.isEmpty() && _pacer.isAtRest() && _mouseHand.isAtRest();
   }

   public final void elapse(int cycles) {
      _pacer.elapse(cycles);
      _pastedText.typeOn(_pacer);
   }

   public final void run(AltoHardware machine, int cycles) {
      if (staysAtRest()) {
         machine.run(cycles);
         return;
      }
      _mouseHand.run(machine, cycles);
      elapse(cycles);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("pacer");
      _pacer.saveTo(writer);
      writer.closeSection();
      writer.openSection("pasted text");
      _pastedText.saveTo(writer);
      writer.closeSection();
      writer.openSection("mouse hand");
      _mouseHand.saveTo(writer);
      writer.closeSection();
   }

   public final void restoreFrom(SnapshotReader reader) {
      _rest.inputArrived();
      reader.openSection("pacer");
      _pacer.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("pasted text");
      _pastedText.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("mouse hand");
      _mouseHand.restoreFrom(reader);
      reader.closeSection();
   }

   public void dispose() {
   }

}
