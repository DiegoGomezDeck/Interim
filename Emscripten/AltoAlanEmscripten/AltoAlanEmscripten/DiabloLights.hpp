#ifndef DiabloLights_hpp
#define DiabloLights_hpp

#include "activity/DiskActivity.hpp"


class DiabloLights {
private:
  const bool         _loaded;
  const DiskActivity _activity;
  const int          _diskWordCycles;

public:
  DiabloLights(bool loaded, const DiskActivity& activity, int diskWordCycles);

  bool isLoaded() const;

  bool isReading() const;

  bool isWriting() const;

  bool isSeeking() const;

  int cylinder() const;

  int head() const;

  int sector() const;

};


#endif
