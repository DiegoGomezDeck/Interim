#include "PacedInput.hpp"


PacedInput::PacedInput(InputDevices* devices) :
  _pacer(devices),
  _pastedText()
{
}

InputPacer* PacedInput::pacer() {
  return &_pacer;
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
