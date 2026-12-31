#include "BandPass.hpp"

#include "hardwaresound/SoundMath.hpp"

#include <cmath>


BandPass::BandPass(double low, double high, int framesPerSecond) :
  _width(widthOf(low, high, framesPerSecond)),
  _input(_width / (1 + _width)),
  _output1Part(2 * std::cos(omega(low, high, framesPerSecond)) / (1 + _width)),
  _output2Part((1 - _width) / (1 + _width)),
  _input1(0),
  _input2(0),
  _output1(0),
  _output2(0)
{
}

double BandPass::omega(double low, double high, int framesPerSecond) {
  return SoundMath::TURN * std::sqrt(low * high) / framesPerSecond;
}

double BandPass::widthOf(double low, double high, int framesPerSecond) {
  return std::sin(omega(low, high, framesPerSecond)) * (high - low) / (2 * std::sqrt(low * high));
}

double BandPass::next(double input) {
  const double output = _input * (input - _input2) + _output1Part * _output1 - _output2Part * _output2;
  _input2  = _input1;
  _input1  = input;
  _output2 = _output1;
  _output1 = output;
  return output;
}
