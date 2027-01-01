#include "PacedInput.hpp"

#include "words/Conversions.hpp"


PacedInput::PacedInput(InputDevices* devices) :
  _bootKeys(devices->keyboard()),
  _pacer(devices),
  _pastedText(),
  _mouseHand(devices->mouse()),
  _rest()
{
  devices->keyboard()->connect(&_bootKeys);
  _pacer.connect(&_rest);
  _mouseHand.connect(&_rest);
}

InputPacer* PacedInput::pacer() {
  return &_pacer;
}

MouseHand* PacedInput::mouseHand() {
  return &_mouseHand;
}

void PacedInput::holdToBoot(const std::vector<AltoKey>& keys) {
  _rest.inputArrived();
  _bootKeys.hold(keys);
}

void PacedInput::mouseMoved(int dx, int dy) {
  _mouseHand.move(dx, dy);
}

void PacedInput::paste(const std::string& text) {
  _rest.inputArrived();
  for (int index = 0; index < Conversions::lengthOf(text); index++) {
    _pastedText.add(Conversions::codeAt(text, index));
  }
}

bool PacedInput::isAtRest() const {
  return !_bootKeys.areHeld() && _pastedText.isEmpty() && _pacer.isAtRest() && _mouseHand.isAtRest();
}

bool PacedInput::staysAtRest() {
  if (!_rest.isKnown() && isAtRest()) {
    _rest.remember();
  }
  return _rest.isKnown();
}

void PacedInput::elapse(int cycles) {
  _bootKeys.releaseOnceRead();
  _pacer.elapse(cycles);
  _pastedText.typeOn(&_pacer);
}

void PacedInput::run(AltoHardware* machine, int cycles) {
  if (staysAtRest()) {
    machine->run(cycles);
    return;
  }
  _mouseHand.run(machine, cycles);
  elapse(cycles);
}

void PacedInput::saveTo(SnapshotWriter* writer) const {
  writer->openSection("boot keys");
  _bootKeys.saveTo(writer);
  writer->closeSection();
  writer->openSection("pacer");
  _pacer.saveTo(writer);
  writer->closeSection();
  writer->openSection("pasted text");
  _pastedText.saveTo(writer);
  writer->closeSection();
  writer->openSection("mouse hand");
  _mouseHand.saveTo(writer);
  writer->closeSection();
}

void PacedInput::restoreFrom(SnapshotReader* reader) {
  _rest.inputArrived();
  reader->openSection("boot keys");
  _bootKeys.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("pacer");
  _pacer.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("pasted text");
  _pastedText.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("mouse hand");
  _mouseHand.restoreFrom(reader);
  reader->closeSection();
}
