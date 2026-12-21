#ifndef TridentLights_hpp
#define TridentLights_hpp

#include "activity/DiskActivity.hpp"


class TridentLights {
private:
  const bool         _loaded;
  const DiskActivity _activity;

public:
  TridentLights(bool loaded, const DiskActivity& activity);

  bool isLoaded() const;

  bool isReading() const;

  bool isWriting() const;

};


#endif
