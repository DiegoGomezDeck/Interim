#include "DiabloLights.hpp"


DiabloLights::DiabloLights(bool loaded, const DiskActivity& activity, int diskWordCycles) :
  _loaded(loaded),
  _activity(activity),
  _diskWordCycles(diskWordCycles)
{
}

bool DiabloLights::isLoaded() const {
  return _loaded;
}

bool DiabloLights::isReading() const {
  return _activity.wordsRead() > 0 && _diskWordCycles > 0 && !isWriting();
}

bool DiabloLights::isWriting() const {
  return _activity.wordsWritten() > 0;
}

bool DiabloLights::isSeeking() const {
  return _activity.cylinderChanges() > 0;
}

int DiabloLights::cylinder() const {
  return _activity.cylinder();
}

int DiabloLights::head() const {
  return _activity.head();
}

int DiabloLights::sector() const {
  return _activity.sector();
}
