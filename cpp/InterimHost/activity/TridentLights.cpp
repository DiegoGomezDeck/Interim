#include "TridentLights.hpp"


TridentLights::TridentLights(bool loaded, const DiskActivity& activity) :
  _loaded(loaded),
  _activity(activity)
{
}

bool TridentLights::isLoaded() const {
  return _loaded;
}

bool TridentLights::isReading() const {
  return _activity.wordsRead() > 0 && !isWriting();
}

bool TridentLights::isWriting() const {
  return _activity.wordsWritten() > 0;
}
