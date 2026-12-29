#include "TridentLights.hpp"


TridentLights::TridentLights(const DiskActivity* activity) :
  _activity(activity),
  _isLoaded(false)
{
}

void TridentLights::load() {
  _isLoaded = true;
}

bool TridentLights::isLoaded() const {
  return _isLoaded;
}

bool TridentLights::isReading() const {
  return _activity->wordsRead() > 0 && !isWriting();
}

bool TridentLights::isWriting() const {
  return _activity->wordsWritten() > 0;
}
