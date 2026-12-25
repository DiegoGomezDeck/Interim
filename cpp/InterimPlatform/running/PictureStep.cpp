#include "PictureStep.hpp"


PictureStep::PictureStep(int station, const std::string& path) :
  _station(station),
  _path(path)
{
}

long long PictureStep::cycles() const {
  return 0;
}

void PictureStep::performOn(OperatedRoom* room) const {
  room->savePicture(_station, _path);
}
