#ifndef TridentLights_hpp
#define TridentLights_hpp

#include "activity/DiskActivity.hpp"


class TridentLights {
private:
  const DiskActivity* const _activity;
  bool                      _isLoaded;

public:
  explicit TridentLights(const DiskActivity* activity);

  void load();

  bool isLoaded() const;

  bool isReading() const;

  bool isWriting() const;

};


#endif
