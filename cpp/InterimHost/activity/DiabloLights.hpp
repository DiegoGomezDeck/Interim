#ifndef DiabloLights_hpp
#define DiabloLights_hpp

#include "activity/DiskActivity.hpp"
#include "activity/TaskActivity.hpp"


class DiabloLights {
private:
  const DiskActivity* const _activity;
  const TaskActivity* const _tasks;
  bool                      _isLoaded;

public:
  DiabloLights(const DiskActivity* activity, const TaskActivity* tasks);

  void load();

  bool isLoaded() const;

  bool isReading() const;

  bool isWriting() const;

  bool isSeeking() const;

  int cylinder() const;

  int head() const;

  int sector() const;

};


#endif
