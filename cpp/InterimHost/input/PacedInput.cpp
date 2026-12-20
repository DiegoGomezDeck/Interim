#include "PacedInput.hpp"


PacedInput::PacedInput(InputDevices* devices) :
  _pacer(devices),
  _pastedText(),
  _mouseHand(devices->mouse())
{
}

InputPacer* PacedInput::pacer() {
  return &_pacer;
}

MouseHand* PacedInput::mouseHand() {
  return &_mouseHand;
}

void PacedInput::mouseMoved(int dx, int dy) {
  _mouseHand.move(dx, dy);
}

void PacedInput::paste(const std::string& text) {
  for (const char character : text) {
    _pastedText.add((unsigned char) character);
  }
}

void PacedInput::elapse(int cycles) {
  _pacer.elapse(cycles);
  _pastedText.typeOn(&_pacer);
}

void PacedInput::run(AltoHardware* machine, int cycles) {
  _mouseHand.run(machine, cycles);
  elapse(cycles);
}
