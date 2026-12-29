#ifndef DiabloLightsRig_hpp
#define DiabloLightsRig_hpp

#include "activity/DiabloLights.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/TaskActivity.hpp"
#include "microcode/Task.hpp"


class DiabloLightsRig {
public:
  DiskActivity disk;
  TaskActivity tasks;
  DiabloLights lights;

  DiabloLightsRig() :
    disk(),
    tasks(),
    lights(&disk, &tasks)
  {
  }

  void runDiskWordTask() {
    tasks.countCycle(Task::KWD);
  }

};


#endif
