#ifndef ActivityJSON_hpp
#define ActivityJSON_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "activity/DiabloLights.hpp"
#include "activity/TridentLights.hpp"
#include "disk/DiskUnit.hpp"
#include "microcode/Task.hpp"

#include <string>


class ActivityJSON {
private:
  static std::string booleanOf(bool value);

  static std::string text(const std::string& value);

  static std::string groups(const AltoHardwareActivity& activity);

  static std::string task(const AltoHardwareActivity& activity, Task task);

  static std::string tasks(const AltoHardwareActivity& activity);

  static std::string drive(const std::string& name, const DiabloLights& lights);

  static std::string place(const DiabloLights& lights);

  static std::string tridents(const AltoHardwareActivity& activity);

  static std::string trident(int drive, const TridentLights& lights);

public:
  static std::string of(const AltoHardwareActivity& activity, bool halted);

};


#endif
