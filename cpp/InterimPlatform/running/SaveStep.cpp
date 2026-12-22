#include "SaveStep.hpp"


SaveStep::SaveStep(int station, const std::string& path) :
  _station(station),
  _path(path)
{
}

long long SaveStep::cycles() const {
  return 0;
}

void SaveStep::performOn(OperatedRoom* room) const {
  room->saveTridentPack(_station, _path);
}
