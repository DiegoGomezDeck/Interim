#include "NoMachine.hpp"


NoMachine::NoMachine() :
  _devices(),
  _input(&_devices)
{
}

PacedInput* NoMachine::input() {
  return &_input;
}

void NoMachine::connectAudioSink(AudioSink*) {
}
