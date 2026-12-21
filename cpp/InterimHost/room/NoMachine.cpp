#include "NoMachine.hpp"


NoMachine::NoMachine() :
  _devices(),
  _input(&_devices),
  _pointer()
{
}

PacedInput* NoMachine::input() {
  return &_input;
}

Pointer* NoMachine::pointer() {
  return &_pointer;
}

void NoMachine::connectAudioSink(AudioSink*) {
}
