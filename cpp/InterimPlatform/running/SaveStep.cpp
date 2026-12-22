#include "SaveStep.hpp"


SaveStep::SaveStep(int station, const std::string& path) :
  _station(station),
  _path(path)
{
}

void SaveStep::performOn(OperatedRoom* room) const {
  room->saveTridentPack(_station, _path);
}
