#include "HyTypeWork.hpp"


HyTypeWork::HyTypeWork() :
  _across(0),
  _down(0),
  _isAtWork(false),
  _hasNewSheet(false),
  _strikes()
{
}

void HyTypeWork::carriageAt(double across) {
  _across   = across;
  _isAtWork = true;
}

void HyTypeWork::paperAt(double down) {
  _down     = down;
  _isAtWork = true;
}

void HyTypeWork::takeNewSheet() {
  _strikes.clear();
  _hasNewSheet = true;
  _isAtWork    = true;
}

void HyTypeWork::struck() {
  _strikes.push_back(HyTypeStrike(_across, _down));
  _isAtWork = true;
}

void HyTypeWork::recover(const std::vector<HyTypeStrike>& strikes) {
  for (const HyTypeStrike& strike : strikes) {
    _strikes.push_back(strike);
  }
  _hasNewSheet = !strikes.empty();
}

void HyTypeWork::startFrame() {
  _strikes.clear();
  _hasNewSheet = false;
  _isAtWork    = false;
}

bool HyTypeWork::isAtWork() const {
  return _isAtWork;
}

bool HyTypeWork::hasNewSheet() const {
  return _hasNewSheet;
}

bool HyTypeWork::isToShow() const {
  return _isAtWork || _hasNewSheet;
}

double HyTypeWork::across() const {
  return _across;
}

double HyTypeWork::down() const {
  return _down;
}

const std::vector<HyTypeStrike>& HyTypeWork::strikes() const {
  return _strikes;
}
